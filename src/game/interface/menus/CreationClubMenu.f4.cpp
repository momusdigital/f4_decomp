// Functions of game/interface/menus/CreationClubMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdlib.h>
#include <memory>
#include <functional>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <windows.h>
#include <intrin.h>
#include "shared/IMenu.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSScaleformExternalTexture.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/FixedString.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSStaticStringT.h"
#include "types/ControlMap.h"
#include "types/BSSystemFileStorage.h"
#include "types/FileFinder.h"
#include "enums/BSContainer.h"

// @f4 0x140b46840  game/interface/menus/CreationClubMenu.cpp:3669
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CreationClubMenu_Call {
// src: PC_PDB_2019 0x140b46840
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


template <class T, int N, class P>
class BSStringT {
public:
  BSStringT(const T* apString) : pString(0), sLen(0), sSize(0) { Set(apString, 0); }
  ~BSStringT() {}
  BSStringT& operator=(BSStringT&& aOther) {
    T* pOld = pString;
    pString = aOther.pString;
    sLen = aOther.sLen;
    sSize = aOther.sSize;
    if (pOld)
      MemoryManager::Instance().Deallocate(pOld, false);
    return *this;
  }
  bool Set(const T* apString, uint64_t aLength);
  __forceinline void Assign(const T* apString) { *this = BSStringT(apString); }
  T* QBuffer() const { return pString; }
  const T* QString() const { const T* p = QBuffer(); return p ? p : ""; }
  bool operator==(const T* apRight) const {
    const T* apLeft = pString ? pString : "";
    if (apRight) {
      if (_stricmp(apLeft, apRight) != 0)
        return false;
    } else if (pString) {
      return false;
    }
    return true;
  }

  T* pString;
  uint16_t sLen;
  uint16_t sSize;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
};

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_TypeMask = 0x8F
  };

  class ObjectInterface {
  public:
    bool GetMember(void* apData, const char* apName, Value* apValue, bool abIsDisplayObject) const;
    void ObjectRelease(Value* apValue, void* apData);
  };

  union ValueUnion {
    int IValue;
    double NValue;
    bool BValue;
    const char* pString;
    const char** pStringManaged;
    void* pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }

  bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
  bool IsBool() const { return GetType() == VT_Boolean; }
  bool IsString() const { return GetType() == VT_String; }
  bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
  bool GetBool() const { return mValue.BValue; }
  int GetInt() const { return mValue.IValue; }
  double GetNumber() const { return mValue.NValue; }
  const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
  __forceinline void SetBoolean(bool abValue) {
    if (IsManagedValue())
      ReleaseManagedValue();
    mValue.BValue = abValue;
    Type = VT_Boolean;
  }
  bool GetMember(const char* apName, Value* apValue) const {
    return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
  }

  ObjectInterface* pObjectInterface;  // 0x00
  uint32_t Type;                      // 0x08
  ValueUnion mValue;                  // 0x10
  uint64_t DataAux;                   // 0x18
};

namespace FunctionHandler {
struct Params {
  Value* pRetVal;
  Movie* pMovie;
  Value* pThis;
  Value* pArgsWithThisRef;
  Value* pArgs;
  unsigned int ArgCount;
  void* pUserData;
};
}
}
}

struct VirtualKeyboardInfo {
  VirtualKeyboardInfo()
      : pStartingText(0), pDoneCallback(0), pCancelCallback(0), pUserParam(0), uiMaxChars(0x40), uiUnk24(0),
        bUnk28(false), bUnk29(false) {}

  const char* pStartingText;               // 0x00
  void (*pDoneCallback)(void*, const char*);  // 0x08
  void* pCancelCallback;                   // 0x10
  void* pUserParam;                        // 0x18
  uint32_t uiMaxChars;                     // 0x20
  uint32_t uiUnk24;                        // 0x24
  bool bUnk28;                             // 0x28
  bool bUnk29;                             // 0x29
};

class BSVirtualKeyboardDevice {
public:
  virtual void Initialize();
  virtual void Poll();
  virtual void Shutdown();
  virtual void IsConnected();
  virtual void v4();
  virtual void ClearInputState();
  virtual void Start(const VirtualKeyboardInfo* apInfo);
};

class BSInputDeviceManager {
public:
  BSVirtualKeyboardDevice* QVkeyboard();
};


extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern BSString CreationClub_CurrentCreation_at_98;
extern BSString CreationClub_strCurrentCreationId;

extern SettingT<INISettingCollection> sCClubOKSoundFile;
extern SettingT<INISettingCollection> sCClubCancelSoundFile;
extern SettingT<INISettingCollection> sCClubFocusSoundFile;
extern SettingT<INISettingCollection> sCClubTabLeftSoundFile;
extern SettingT<INISettingCollection> sCClubTabRightSoundFile;
extern SettingT<INISettingCollection> sCClubPopupSoundFile;

namespace UIUtils {
void PlayMenuSound(const char* apName);
}

namespace CreationClub {
void InitCreationClubMenu(Scaleform::GFx::Value& a, Scaleform::GFx::Value& b, Scaleform::GFx::Value& c);
void ConfirmCloseCC();
bool AttemptToCloseCreationClub();
bool AttemptLogin(const char* apName, const char* apPassword, bool abSave);
void PopulateEULA(bool abShow);
void AcceptLegalDocument(int aiDocument);
void CreateQuickAccount(Scaleform::GFx::Value& arValue, bool abA, bool abB);
void GetCreationDetails(const BSString& arId);
void OpenStoreDialog();
void PurchaseMod(BSString& arId);
void LoadThumbnail(Scaleform::GFx::Value& arValue);
void OnDisplayImage(Scaleform::GFx::Value& arValue);
void UnregisterImage(Scaleform::GFx::Value& arValue);
void QueueBundleDownload(Scaleform::GFx::Value& arValue);
void QueueCreationDownload(Scaleform::GFx::Value& arValue);
void VirtualKeyboardDone(void* apUser, const char* apText);
}

class CreationClubMenu {
public:
  virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
};

void CreationClubMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params) {
  switch (static_cast<int>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
      CreationClub::InitCreationClubMenu(params.pArgs[0], params.pArgs[1], params.pArgs[2]);
      break;
    case 1:
      CreationClub::ConfirmCloseCC();
      break;
    case 2:
      params.pRetVal->SetBoolean(CreationClub::AttemptToCloseCreationClub());
      break;
    case 3: {
      BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(true);
      uint32_t uiArgCount = params.ArgCount;
      VirtualKeyboardInfo info;
      if (uiArgCount >= 1 && params.pArgs[0].IsString())
        info.pStartingText = params.pArgs[0].GetString();
      if (uiArgCount >= 2 && params.pArgs[1].IsBool())
        info.bUnk29 = params.pArgs[1].GetBool();
      info.uiMaxChars = 0x40;
      info.pDoneCallback = &CreationClub::VirtualKeyboardDone;
      info.uiUnk24 = 0x15e;
      BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->QVkeyboard()->Start(&info);
      break;
    }
    case 4:
      BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(false);
      break;
    case 7:
      CreationClub::AttemptLogin(params.pArgs[0].GetString(), params.pArgs[1].GetString(), false);
      break;
    case 8:
      CreationClub::PopulateEULA(false);
      break;
    case 9:
      CreationClub::AcceptLegalDocument(params.pArgs[0].GetInt());
      break;
    case 10:
      CreationClub::CreateQuickAccount(params.pArgs[0], params.pArgs[1].GetBool(), params.pArgs[2].GetBool());
      break;
    case 11:
      CreationClub_strCurrentCreationId.Assign(params.pArgs[0].GetString());
      CreationClub::GetCreationDetails(CreationClub_strCurrentCreationId);
      break;
    case 12:
      CreationClub::OpenStoreDialog();
      break;
    case 13:
      if (CreationClub_strCurrentCreationId == CreationClub_CurrentCreation_at_98.QString()) {
        BSTArray<BSString, BSScrapArrayAllocator> kButtonText;
        if (static_cast<int>(params.pArgs[0].GetNumber()) >= 0)
          CreationClub::PurchaseMod(CreationClub_strCurrentCreationId);
      }
      break;
    case 14:
      UIUtils::PlayMenuSound(sCClubCancelSoundFile.uValue.str);
      break;
    case 15:
      UIUtils::PlayMenuSound(sCClubOKSoundFile.uValue.str);
      break;
    case 16:
      UIUtils::PlayMenuSound(sCClubFocusSoundFile.uValue.str);
      break;
    case 17:
      UIUtils::PlayMenuSound(sCClubTabLeftSoundFile.uValue.str);
      break;
    case 18:
      UIUtils::PlayMenuSound(sCClubTabRightSoundFile.uValue.str);
      break;
    case 19:
      UIUtils::PlayMenuSound(sCClubPopupSoundFile.uValue.str);
      break;
    case 20:
      CreationClub::LoadThumbnail(*params.pArgs);
      break;
    case 22:
      CreationClub::OnDisplayImage(*params.pArgs);
      break;
    case 21:
      CreationClub::UnregisterImage(*params.pArgs);
      break;
    case 23: {
      Scaleform::GFx::Value isBundle;
      params.pArgs[0].GetMember("IsBundle", &isBundle);
      if (isBundle.GetBool())
        CreationClub::QueueBundleDownload(*params.pArgs);
      else
        CreationClub::QueueCreationDownload(*params.pArgs);
      break;
    }
  }
}
}   // namespace ns_CreationClubMenu_Call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b46e20  game/interface/menus/CreationClubMenu.cpp:3851
namespace ns_CreationClubMenu_OnRightStickInput {
// src: PC_PDB_2019 0x140b46e20

// The engine's per-thread allocation tag, at offset 0x9c0 of the thread-local block.
// src: reasoned name
extern "C" __declspec(thread) int etMemContextS;

namespace Scaleform
{
namespace GFx
{

// One ActionScript value. Only the layout and the members this unit touches are declared.
// src: PC_PDB_2019 (Scaleform::GFx::Value)
class Value
{
public:
	// The interface a value hands member calls to.
	// src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
	class ObjectInterface
	{
	public:
		bool Invoke(void* pthis, Value* pRetVal, const char* pMethodName,
			const Value* pArgs, unsigned __int64 nArgs, bool bDisplayObject);
		void ObjectRelease(Value* pValue, void* pData);
	};

	enum ValueType
	{
		VT_Undefined     = 0,
		VT_Null          = 1,
		VT_Boolean       = 2,
		VT_Int           = 3,
		VT_UInt          = 4,
		VT_Number        = 5,
		VT_String        = 6,
		VT_StringW       = 7,
		VT_Object        = 8,
		VT_Array         = 9,
		VT_DisplayObject = 10
	};

	Value(double anNumber) : pInterface(0), Type(VT_Number), NValue(anNumber) {}

	~Value()
	{
		if ((unsigned char)(Type >> 6) & 1)
		{
			pInterface->ObjectRelease(this, pData);
			pInterface = 0;
		}
		Type = 0;
	}

	bool Invoke(const char* pMethodName, Value* pArgs, unsigned __int64 nArgs,
		Value* pRetVal = 0)
	{
		return pInterface->Invoke(pData, pRetVal, pMethodName, pArgs, nArgs,
			(Type & 0x8F) == (unsigned)VT_DisplayObject);
	}

	ObjectInterface* pInterface;   // +0x00
	unsigned int Type;             // +0x08
	unsigned int unk00C;           // +0x0c
	union
	{
		double NValue;             // +0x10
		void* pData;
		const char* pString;
	};
	void* pExtra;                  // +0x18
};

} // namespace GFx
} // namespace Scaleform

// Marks the thread's allocation tag for the lifetime of the object.
// src: reasoned name
class AllocTagScope
{
public:
	explicit AllocTagScope(int aTag) : m_oldTag(etMemContextS) { etMemContextS = aTag; }
	~AllocTagScope() { etMemContextS = m_oldTag; }

private:
	int m_oldTag;
};

// src: PC_PDB_2019 0x140b46e20
class CreationClubMenu
{
public:
	char pad000[0x20];

	Scaleform::GFx::Value menuObj;   // +0x20

protected:
	void OnRightStickInput(float afXDelta, float afYDelta);
};

// src: PC_PDB_2019 0x140b46e20
void CreationClubMenu::OnRightStickInput(float afXDelta, float afYDelta)
{
	AllocTagScope tag(0x42);

	Scaleform::GFx::Value params[2] = { afXDelta, afYDelta };
	menuObj.Invoke("OnRightStickInput", params, 2);
}
}   // namespace ns_CreationClubMenu_OnRightStickInput

// @f4 0x140b4b130  game/interface/menus/CreationClubMenu.cpp:153
namespace ns_CreationClubPluginUtility_GetPluginFilesFromManifest {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual int Seek(size_t offset, int origin) const;
    virtual int Read(size_t size, unsigned char* destination) const;
};


extern void** AssignStringHandle(void** handle, const char* value);

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    void** Assign(const char* value) { return AssignStringHandle(&pData, value); }
    void* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char*);
    BSFixedString(const BSFixedStringCS&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&&);
    const char* QString() const;
    void* pData;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned Add(T&&);
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern unsigned BSFixedStringCS_QEmptyString_local_static_guard;
extern void atexit_BSFixedStringCS_QEmptyString_empty();
extern const char str_empty[];

extern const char str_esm_2[];  // Master file extension in the shared suffix pool.
template<class T>
inline int ReadValue(const BSSystemFileStorage& manifest, T& result)
{
    T value;
    int error = manifest.Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
    if (!error)
        result = value;
    return error;
}

namespace CreationClubPluginUtility {
// src: named symbol for the manifest plugin reader
void GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedString>& aPluginFiles)
{
    if (!arManifestFile.IsGood())
        return;
    arManifestFile.Seek(0, 0);
    BSFixedString stringHolder;
    for (;;) {
        int error;
        {
            BSFixedStringCS record;
            unsigned short length = 0;
            error = ReadValue(arManifestFile, length);
            unsigned count = length;
            if (!error) {
                if (count) {
                    MemoryManager::AutoScrapBuffer buffer(count + 1, 8);
                    char* chars = static_cast<char*>(buffer.pPtr);
                    error = arManifestFile.Read(count, reinterpret_cast<unsigned char*>(chars));
                    chars[count] = '\0';
                    record.Assign(chars);
                } else {
                    if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
                        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
                        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(str_empty);
                        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
                    }
                    record = BSFixedStringCS_QEmptyString_empty;
                }
            }
            stringHolder = BSFixedString(record);
        }
        if (error)
            break;
        const char* slash = strrchr(stringHolder.QString(), '/');
        const char* extension = strrchr(stringHolder.QString(), '.');
        if (!slash)
            slash = strrchr(stringHolder.QString(), '\\');
        if (extension && *extension && slash && *slash &&
            (!_stricmp(extension, str_esm_2) ||
             !_stricmp(extension, ".esp") || !_stricmp(extension, ".esl")))
            aPluginFiles.Add(BSFixedString(slash + 1));
    }
}
}
}   // namespace ns_CreationClubPluginUtility_GetPluginFilesFromManifest

// @f4 0x140b4b390  game/interface/menus/CreationClubMenu.cpp:183
namespace ns_CreationClubPluginUtility_DeleteFilesUsingManifest {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

class BSFixedStringCS;
extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern "C" void atexit_BSFixedStringCS_QEmptyString_empty();

namespace BSStringPool { class Entry; }

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs);
    BSFixedStringCS& operator<<(const char* apString);

    static const BSFixedStringCS& QEmptyString()
    {
        if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS("");
            atexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        return BSFixedStringCS_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedStringCS& arString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arRhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};


template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    operator const T*() const { return pString ? pString : ""; }
    int SPrintF(const T* apFormat, ...);

private:
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};


namespace BSStorageDefs {
    enum ErrorCode { kSuccess };   // other values unknown
    enum SeekMode : int;
    class StreamBuffer;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const uint8_t* apBuffer);

    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        T result = T();
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            result = value;
        arValue = result;
        return eResult;
    }

    // Body rebuilt from the game's out-of-line copy (0x1404666e0).
    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength;
        BSStorageDefs::ErrorCode eResult;
        if (abShortLength) {
            uint16_t usLength;
            eResult = Read(usLength);
            uiLength = usLength;
        } else {
            eResult = Read(uiLength);
        }
        if (eResult == BSStorageDefs::kSuccess) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pText = static_cast<char*>(buffer.pPtr);
                eResult = Read(uiLength, reinterpret_cast<uint8_t*>(pText));
                pText[uiLength] = '\0';
                arString << pText;
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return eResult;
    }

protected:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

class BSSystemFile {
public:
    enum ErrorCode { kSuccess };   // other values unknown
    enum AccessMode { kAccessRead };   // name guessed; other values unknown
    enum OpenMode { kOpenDefault };    // name guessed; other values unknown

    static ErrorCode DeleteFileA(const char* apPath);

    unsigned int uiFlags;
    void* hFile;
};

class BSSystemFileStorage : public BSStorage {
public:
    BSSystemFileStorage(const char* apPath, BSSystemFile::AccessMode aAccess, BSSystemFile::OpenMode aOpen);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;

    BSSystemFile kFile;   // name guessed
    bool bUnknown30;      // meaning unknown
    bool bUnknown31;      // meaning unknown
    bool bUnknown32;      // meaning unknown
};

class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    virtual ~BSGameDataSystemUtility();

    uint16_t usUnknown08;    // meaning unknown
    uint8_t ucUnknown0A;     // meaning unknown
    uint32_t uiUnknown0C;    // meaning unknown
    char cUnknown10[0x420];  // text buffer (the constructor clears its first byte); meaning unknown
    uint64_t uiUnknown430;   // meaning unknown
    uint64_t uiUnknown438;   // meaning unknown
    uint64_t uiUnknown440;   // meaning unknown
    uint32_t uiUnknown448;   // meaning unknown
    char cDataPath[260];     // name guessed: folder the manifest paths are relative to
};

class TESFile {
public:
    void SetChecked(bool abChecked);
    bool CloseTES(bool abForce);
};

class TESDataHandler {
public:
    TESFile* GetListFile(const char* apFileName);
    bool RemoveListFile(TESFile* apFile);
    void CloseRegisteredArchive(const BSFixedString& arName);
};


extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler pinstanceS
extern FileFinder* FileFinder_pFinder;       // FileFinder instance (real name unknown)

namespace ModManagerPluginUtility {

// src: PC_PDB_2019 0x140b4b390
void DeleteFilesUsingManifest(const char* strManifestFilename)
{
    BSSystemFile::ErrorCode eDeleteResult = BSSystemFile::kSuccess;
    BSSystemFileStorage manifestFile(strManifestFilename, BSSystemFile::kAccessRead, BSSystemFile::kOpenDefault);
    if (manifestFile.IsGood()) {
        BSFixedString strpath;
        BSStringT<char, 260, FixedLengthMemoryManagementPol> strFilename;
        do {
            BSStorageDefs::ErrorCode eReadResult;
            {
                BSFixedStringCS stringHolder;
                eReadResult = manifestFile.ReadString(stringHolder, true);
                strpath = BSFixedString(stringHolder);
            }
            if (eReadResult != BSStorageDefs::kSuccess)
                break;

            const char* pSlash = strrchr(strpath.QString(), '/');
            const char* pExtension = strrchr(strpath.QString(), '.');
            if (!pSlash)
                pSlash = strrchr(strpath.QString(), '\\');

            if (pExtension && *pExtension && pSlash && *pSlash) {
                if (!_stricmp(pExtension, ".esm") || !_stricmp(pExtension, ".esp") || !_stricmp(pExtension, ".esl")) {
                    TESFile* pFile = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pSlash + 1);
                    if (pFile) {
                        pFile->SetChecked(false);
                        pFile->CloseTES(true);
                        BSTSingletonSDMBase_pinstanceS_TESDataHandler->RemoveListFile(pFile);
                    }
                } else if (!_stricmp(pExtension, ".ba2")) {
                    BSTSingletonSDMBase_pinstanceS_TESDataHandler->CloseRegisteredArchive(pSlash + 1);
                }
            }

            BSGameDataSystemUtility& gameDataUtility = BSGameDataSystemUtility::QInstance();
            strFilename.SPrintF("%s%s", gameDataUtility.cDataPath, strpath.QString());
            if (FileFinder_pFinder->Exist(strFilename, 0, 1, 0xFFFFFFFF))
                eDeleteResult = BSSystemFile::DeleteFileA(strFilename);
        } while (eDeleteResult == BSSystemFile::kSuccess);
    }
}

}
}   // namespace ns_CreationClubPluginUtility_DeleteFilesUsingManifest

// @f4 0x140b4b910  game/interface/menus/CreationClubMenu.cpp:1021
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_SteamAuthLoginCallback {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultFailed = 0x142,
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t LoginSteamAsync(unsigned char* ticket, uint64_t size, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoginSteam = 2,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);
    void DoStandardLogin(bool flag);
    void SteamAuthLoginCallback(int result);
}

// Logs in to Bethesda.net with the user's Steam ticket; with no ticket, logs in the standard way.
// src: PC_PDB_2019 0x140b4b910
void CreationClub::SteamAuthLoginCallback(int result)
{
    unsigned char* strAuthID;
    uint64_t AuthIDSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(strAuthID, AuthIDSize);
    if (strAuthID && *strAuthID) {
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->LoginSteamAsync(strAuthID, AuthIDSize, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            AsyncModRequest* request = new AsyncModRequest(kLoginSteam, handle);
            AddAsyncRequest_NoCreate(request);
            if (request) {
                return;
            }
        }
        ReturnToLoginAfterFailure(BSPlatform::kResultFailed, kLoginSteam);
    } else {
        DoStandardLogin(false);
    }
}
}   // namespace ns_CreationClub_SteamAuthLoginCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4ba30  game/interface/menus/CreationClubMenu.cpp:1044
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_SteamAuthLinkCallback {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t LinkSteamAsync(unsigned char* ticket, uint64_t size, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLinkSteam = 4,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // The menu's movie root and whether it is shown.  src: reasoned
    extern bool CreationClub_bLoginNeedsLink;
    extern Scaleform::GFx::Value CreationClub_LoginObj;

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void SteamAuthLinkCallback(int result);
}

// Links the Bethesda.net account to Steam with the user's Steam ticket; with no ticket, shows the login screen with
// an error.  src: PC_PDB_2019 0x140b4ba30
void CreationClub::SteamAuthLinkCallback(int result)
{
    unsigned char* strAuthID;
    uint64_t AuthIDSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(strAuthID, AuthIDSize);
    if (strAuthID && *strAuthID) {
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->LinkSteamAsync(strAuthID, AuthIDSize, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kLinkSteam, handle));
        }
    } else if (CreationClub_bLoginNeedsLink) {
        Scaleform::GFx::Value args[2];
        args[1] = "FAILED_TO_LINK_TO_STEAM";
        CreationClub_LoginObj.Invoke("ShowLoginScreen", 0, args, 2);
    }
}
}   // namespace ns_CreationClub_SteamAuthLinkCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4bdb0  game/interface/menus/CreationClubMenu.cpp:821
namespace ns_CreationClub_DownloadCallbackFn {
// A string owned by the dictionary entry (only its address is passed on here).
struct BSStringT {
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// One entry of the global name dictionary.  src: CreationClub_DownloadCallbackFn
struct DictionaryEntry {
    uint64_t unk00;
    uint64_t key;    // +0x08, the value searched for
    uint32_t unk10;
    int32_t value;   // +0x14, written from the first argument
    uint64_t unk18;
    BSStringT text;  // +0x20, written from the third argument
};


extern DictionaryEntry** CreationClub_AsyncRequestLog;  // entry table
extern uint32_t CreationClub_AsyncRequestLog_iSize;           // entry count
extern BSReadWriteLock CreationClub_AsyncLogLock;    // guards the table

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // lock_read
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // unlock_read
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* text, const char* source, uint32_t length);  // Set

// Holds the read lock for the duration of the lookup.
struct ReadLockScope {
    BSReadWriteLock* lock;

    explicit ReadLockScope(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
    ~ReadLockScope() { BSReadWriteLock_UnlockRead(lock); }
};

// src: CreationClub_DownloadCallbackFn
void CreationClub_DownloadCallbackFn(int32_t aeResult, uint64_t aRequestID, const char* apModFile) {
    ReadLockScope lock(&CreationClub_AsyncLogLock);

    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < CreationClub_AsyncRequestLog_iSize && index == 0xFFFFFFFF; ++i) {
        if (CreationClub_AsyncRequestLog[i]->key == aRequestID)
            index = i;
    }

    if (index != 0xFFFFFFFF) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&CreationClub_AsyncRequestLog[index]->text, apModFile, 0);
        CreationClub_AsyncRequestLog[index]->value = aeResult;
    }
}
}   // namespace ns_CreationClub_DownloadCallbackFn

// @f4 0x140b4c0b0  game/interface/menus/CreationClubMenu.cpp:959
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_FinishInitCreationClubMenu {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline


// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
    // src: PC_PDB_2019 (bound name)
    void AuthenticateUser();

    uint8_t pad08[0xa0];
    // Called when AuthenticateUser has an answer.  src: reasoned
    void (*authenticateCallback)(int result);   // +A8
};


namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        BNetResult Logout();
        bool IsLoggedIn(bool flag) const;
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete[](void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0) {}

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The menu's textures, the number in use, and two login states.  src: reasoned
    extern DownloadedTextureData* CreationClub_DownloadedTexturesA;
    extern int CreationClub_QueuedActions;
    extern bool CreationClub_bNeedEula;
    extern bool CreationClub_bLoginNeedsLink;

    // src: PC_PDB_2019 (bound names)
    void InitCreationStagingFolders();
    void ShowSpinnerText(const char* text);
    void SteamAuthLoginCallback(int result);
    void onLoginSuccess();
    void DoStandardLogin(bool gotoQuickAccount);
    void FinishInitCreationClubMenu();
}

// Makes the menu's textures and staging folders, then logs in: through Steam when there is a Steam ticket, otherwise
// with the saved login, otherwise on the login screen.  src: PC_PDB_2019 0x140b4c0b0
void CreationClub::FinishInitCreationClubMenu()
{
    CreationClub_QueuedActions = 0;
    CreationClub_DownloadedTexturesA = new DownloadedTextureData[125];
    InitCreationStagingFolders();
    CreationClub_bNeedEula = false;
    CreationClub_bLoginNeedsLink = true;
    unsigned char* strAuthID;
    uint64_t AuthIDSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(strAuthID, AuthIDSize);
    if (strAuthID && *strAuthID) {
        BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
        ShowSpinnerText("$Logging you in...");
        BSSystemUtility::QInstance().authenticateCallback = SteamAuthLoginCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
        if (BSTSingletonSDMBase_pinstanceS_BSPlatform->IsLoggedIn(true)) {
            ShowSpinnerText("$Verifying Connection");
        }
    } else if (BSTSingletonSDMBase_pinstanceS_BSPlatform->IsLoggedIn(true)) {
        onLoginSuccess();
    } else {
        CreationClub_bLoginNeedsLink = false;
        DoStandardLogin(false);
    }
}
}   // namespace ns_CreationClub_FinishInitCreationClubMenu
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c230  game/interface/menus/CreationClubMenu.cpp:1000
namespace ns_CreationClub_PopulateEmail {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

// Heap string: buffer, length, capacity.
struct BSStringT
{
    char* data;         // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A

    void Set(const char* a_text, uint32_t a_length);
};

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kManagedBit = 0x40,
        kTypeMask = 0x8F,
        kDisplayObject = 10
    };

    Value() : objectInterface(0), type(0) {}
    ~Value();
    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};

class MovieRoot;
}}
void UIUtils_CreateManagedString(Scaleform::GFx::MovieRoot* a_movie, Scaleform::GFx::Value* a_value, const char* a_text);
namespace Scaleform { namespace GFx {

class Value::ObjectInterface
{
public:
    void* unk00;          // 00
    MovieRoot* movieRoot;  // 08

    bool SetMember(void* a_data, const char* a_name, const Value& a_value, bool a_isDisplayObject);
    void ObjectRelease(Value* a_value, void* a_data);
};

class MovieRoot
{
public:
    void UIUtils_CreateManagedString(Value* a_value, const char* a_text);
};

inline Value::~Value()
{
    if (IsManaged()) {
        objectInterface->ObjectRelease(this, value.data);
    }
}
} }

extern BSStringT CreationClub_strDefaultEmail;
extern Scaleform::GFx::Value CreationClub_LoginObj;
void CreationClub_PopulateEULA(void* a_arg);
extern char str_empty[];

void CreationClub_PopulateEmail(const char* apString)
{
    BSStringT text;
    text.data = 0;
    text.size = 0;
    text.capacity = 0;
    text.Set(apString, 0);

    char* old = CreationClub_strDefaultEmail.data;
    CreationClub_strDefaultEmail.data = text.data;
    CreationClub_strDefaultEmail.size = text.size;
    CreationClub_strDefaultEmail.capacity = text.capacity;
    if (old) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(old, false);
    }

    Scaleform::GFx::Value tempVal;
    UIUtils_CreateManagedString(CreationClub_LoginObj.objectInterface->movieRoot, &tempVal, CreationClub_strDefaultEmail.data ? CreationClub_strDefaultEmail.data : str_empty);
    CreationClub_LoginObj.objectInterface->SetMember(CreationClub_LoginObj.value.data, "DefaultEmail", tempVal, CreationClub_LoginObj.IsDisplayObject());
    CreationClub_PopulateEULA(0);
}
}   // namespace ns_CreationClub_PopulateEmail

// @f4 0x140b4c3e0  game/interface/menus/CreationClubMenu.cpp:1010
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_onLoginSuccess {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// The engine's dynamic array.  src: PC_PDB_2019 (class name)

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> StringList;
        // src: PC_PDB_2019 (bound names)
        uint64_t GetCreationClubCategoriesListAsync(std::function<void (BNetResult, uint64_t, const StringList&)> callback);
        uint64_t GetWalletBalanceAsync(std::function<void (BNetResult, uint64_t, int)> callback);
    };
}

// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the request type each
    // one makes)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequest6 = 6,
        kRequest7 = 7,
        kRequest8 = 8,
        kCategorySearch = 9,
        kRequest10 = 10,
        kRequest11 = 11,
        kRequest12 = 12,
        kBundleChildren = 13,
        kRequest14 = 14,
        kRequest15 = 15,
        kRequest16 = 16,
        kRequest17 = 17,
        kDownloadCreation = 18,
        kRequest19 = 19,
        kRequest20 = 20,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // The requests that keep more for their answer.  src: PC_PDB_2019 (struct names); layouts src: reasoned (sizes
    // from the allocations)
    struct CategorySearchRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        CategorySearchRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~CategorySearchRequest();
        uint64_t pad20[4];
    };
    struct BundleChildrenRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        BundleChildrenRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~BundleChildrenRequest();
        uint64_t pad20[0x24];
    };
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~GetCreationRequest();
        uint64_t pad20[0x24];
    };
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetIntRequest();
        int value;
    };
    struct SavedGFxValueRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
    struct StringStringRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        StringStringRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~StringStringRequest();
        BSString first;    // +20
        BSString second;   // +30
    };
    struct DownloadCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~DownloadCreationRequest();
        BSString path;     // +20
    };

    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void BnetStringListCallbackFn(BSPlatform::BNetResult result, uint64_t handle,
                                  const BSPlatform::BSBethesdaPlatform::StringList& list);
    void BnetInt32CallbackFn(BSPlatform::BNetResult result, uint64_t handle, int value);
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
    void onLoginSuccess();
}

// CreationClub::AddAsyncRequest (src: PC_PDB_2019 0x140b54b80), written out here so the compiler can inline it as
// the game's build did; marked inline so that this file defines only the function being matched.
// Makes the request object that fits the request type and adds it to the pending requests; null when Bethesda.net
// did not start the request.  src: PC_PDB_2019 0x140b54b80
inline CreationClub::AsyncModRequest* CreationClub::AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent)
{
    if (aID == (uint64_t)-1) {
        return 0;
    }
    AsyncModRequest* request;
    switch (aType) {
    case kCategorySearch:
        request = new CategorySearchRequest(aType, aID, aAffectedContent);
        break;
    case kBundleChildren:
        request = new BundleChildrenRequest(aType, aID, aAffectedContent);
        break;
    case kRequest10:
    case kRequest11:
    case kRequest12:
    case kRequest19:
        request = new GetCreationRequest(aType, aID, aAffectedContent);
        break;
    case kRequest8:
    case kRequest16:
    case kRequest20:
        request = new GetIntRequest(aType, aID, aAffectedContent);
        break;
    case kRequest6:
        request = new SavedGFxValueRequest(aType, aID, Scaleform::GFx::Value(aAffectedContent), 0);
        break;
    case kRequest17:
        request = new StringStringRequest(aType, aID, aAffectedContent);
        break;
    case kDownloadCreation:
        request = new DownloadCreationRequest(aType, aID, aAffectedContent);
        break;
    default:
        request = new AsyncModRequest(aType, aID, aAffectedContent);
        break;
    }
    AddAsyncRequest_NoCreate(request);
    return request;
}

// After a login: tells the movie, then asks Bethesda.net for the Creation Club categories and the wallet balance.
// src: PC_PDB_2019 0x140b4c3e0
void CreationClub::onLoginSuccess()
{
    ShowSpinnerText("$Waiting for data...");
    CreationClub_ManagerObj.Invoke("OnLoginSuccess", 0, 0, 0);
    AddAsyncRequest(kRequest7, BSTSingletonSDMBase_pinstanceS_BSPlatform->GetCreationClubCategoriesListAsync(BnetStringListCallbackFn), 0);
    AddAsyncRequest(kRequest8, BSTSingletonSDMBase_pinstanceS_BSPlatform->GetWalletBalanceAsync(BnetInt32CallbackFn), 0);
}
}   // namespace ns_CreationClub_onLoginSuccess
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c570  game/interface/menus/CreationClubMenu.cpp:1122
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_DoStandardLogin {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        bool GetDefaultNewsOptIn() const;
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
// An empty message.  src: reasoned (points at an empty string)
extern const char* sBNetDeveloperUsername_uValue_str;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_LoginObj;

    // src: PC_PDB_2019 (bound name)
    void DoStandardLogin(bool gotoQuickAccount);
}

// Tells the movie whether news is wanted by default, then shows the quick account page or the login screen.
// src: PC_PDB_2019 0x140b4c570
void CreationClub::DoStandardLogin(bool gotoQuickAccount)
{
    CreationClub_LoginObj.SetMember("GetNewsByDefault", Scaleform::GFx::Value(BSTSingletonSDMBase_pinstanceS_BSPlatform->GetDefaultNewsOptIn()));
    if (gotoQuickAccount) {
        CreationClub_LoginObj.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        Scaleform::GFx::Value usernameVal(sBNetDeveloperUsername_uValue_str);
        CreationClub_LoginObj.Invoke("ShowLoginScreen", 0, &usernameVal, 1);
    }
}
}   // namespace ns_CreationClub_DoStandardLogin
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c6c0  game/interface/menus/CreationClubMenu.cpp:1144
namespace ns_CreationClub_AttemptLogin {
extern char MemoryManager_Instance_cbuffer[]; // src: PC_PDB_2019, memory manager storage
extern unsigned int MemoryManager_Instance_uiinitFence; // src: PC_PDB_2019, memory manager initialization fence

// src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* fence);
};


// src: PC_PDB_2019
template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT {
public:
    explicit BSStringT(const Char* text) : data(nullptr), length(0), capacity(0)
    {
        Set(text, 0);
    }

    BSStringT& operator=(BSStringT&& other)
    {
        Char* oldData = data;
        data = other.data;
        length = other.length;
        capacity = other.capacity;
        if (oldData)
            MemoryManager::GetSingleton()->Deallocate(oldData, false);
        return *this;
    }

    bool Set(const Char* text, unsigned __int64 length);

private:
    Char* data;
    unsigned short length;
    unsigned short capacity;
};

namespace BSPlatform {
// src: PC_PDB_2019; enumerator inferred from the failed login path.
enum BNetResult { kLoginRequestFailed = 0x142 };

// src: PC_PDB_2019
class BSBethesdaPlatform {
public:
    BNetResult Logout();
    unsigned __int64 LoginAsync(const char* username, const char* password,
                                std::function<void(BNetResult, unsigned __int64)> callback);
};
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform; // src: PC_PDB_2019, platform singleton
extern BSStringT<char, -1, DynamicMemoryManagementPol> CreationClub_strLastUsername; // src: reasoned name, stored username
extern BSStringT<char, -1, DynamicMemoryManagementPol> CreationClub_strLastPassword; // src: reasoned name, stored password
extern int CreationClub_AuthResult; // src: reasoned name, pending authentication result

namespace CreationClub {
// src: PC_PDB_2019; enumerators inferred from the two login modes.
enum ASYNC_REQUEST_TYPE { kDevLogin = 1, kLogin = 3 };
struct AsyncModRequest; // src: PC_PDB_2019

// src: PC_PDB_2019
void StandardBnetCallbackFn(BSPlatform::BNetResult result, unsigned __int64 requestID);
void ShowSpinnerText(const char* text);
AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE type, unsigned __int64 requestID, const char* identifier);
bool ProcessAuthResult();
void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);

// src: PC_PDB_2019 0x140b4c6c0
bool AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin)
{
    bool loggedIn = false;
    if (astrUsername && *astrUsername && astrPassword && *astrPassword) {
        BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
        BSPlatform::BSBethesdaPlatform* platform = BSTSingletonSDMBase_pinstanceS_BSPlatform;
        const unsigned __int64 requestID = platform->LoginAsync(
            astrUsername, astrPassword, std::function<void(BSPlatform::BNetResult, unsigned __int64)>(StandardBnetCallbackFn));

        CreationClub_strLastUsername = BSStringT<char, -1, DynamicMemoryManagementPol>(astrUsername);
        CreationClub_strLastPassword = BSStringT<char, -1, DynamicMemoryManagementPol>(astrPassword);

        if (requestID != static_cast<unsigned __int64>(-1)) {
            ShowSpinnerText("$Logging you in...");
            AddAsyncRequest(aIsDevLogin ? kDevLogin : kLogin, requestID, nullptr);
            loggedIn = true;
        } else if (CreationClub_AuthResult) {
            ProcessAuthResult();
        } else {
            ReturnToLoginAfterFailure(BSPlatform::kLoginRequestFailed, aIsDevLogin ? kDevLogin : kLogin);
        }
    }
    return loggedIn;
}
}
}   // namespace ns_CreationClub_AttemptLogin

// @f4 0x140b4cca0  game/interface/menus/CreationClubMenu.cpp:1224
namespace ns_CreationClub_ProcessAuthResult {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The login movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_LoginObj;
// The result of the last sign-in (0 when it worked).  src: reasoned
extern int32_t CreationClub_AuthResult;

namespace CreationClub {
// CreationClub::ProcessAuthResult  // src: modding community (Buffout 4 PDB)
bool ProcessAuthResult();

// After a failed sign-in, shows the login screen again with the error; true when the sign-in worked.
bool ProcessAuthResult()
{
    Scaleform::GFx::Value errorString("BNET_UNKNOWN_ERROR");
    if (CreationClub_AuthResult != 0) {
        CreationClub_LoginObj.Invoke("ShowLoginScreen_AfterFailure", 0, &errorString, 1);
    }
    return CreationClub_AuthResult == 0;
}
}
}   // namespace ns_CreationClub_ProcessAuthResult

// @f4 0x140b4df00  game/interface/menus/CreationClubMenu.cpp:1325
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CreationClub_AddCreationInfoToMap {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The kit's BSFixedString is data only, so its constructor, destructor and QString are called by address.
extern BSFixedString* BSFixedString_ctor(BSFixedString* self);
extern void BSFixedString_dtor(BSFixedString* self);
extern const char* BSFixedString_QString(const BSFixedString* self);
// A BSFixedString that runs the game's constructor and destructor (the kit class declares neither).
class BSFixedStringObject : public BSFixedString {
public:
  BSFixedStringObject() { BSFixedString_ctor(this); }
  ~BSFixedStringObject() { BSFixedString_dtor(this); }
  const char* QString() const { return BSFixedString_QString(this); }
};

// bscore/bstarray.h: the kit's BSTArray template is an empty shell and BSScrapArray is only forward-declared there,
// so the members this function inlines are written here.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
  ~BSScrapArray() {
    if (QBuffer()) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned auiStartIndex, unsigned auiCount) {
    T* pItem = static_cast<T*>(QBuffer()) + auiStartIndex;
    for (unsigned i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T* begin() { return size == 0 ? 0 : static_cast<T*>(QBuffer()); }
  T* end() { return size == 0 ? 0 : static_cast<T*>(QBuffer()) + size; }
};

// A heap string with a 16-bit length and capacity (bscore/bsstring.h); only c_str is used here.
template <class T>
class BSStringT {
public:
  const T* c_str() const { return pString ? pString : ""; }
  T* pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_Number = 5,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  class ObjectInterface {
  public:
    virtual ~ObjectInterface();
    void ObjectRelease(Value* val, void* pobj);
    bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
    Movie* pMovieRoot;
  };
  union ValueUnion {
    int IValue;
    unsigned UIValue;
    double NValue;
    bool BValue;
    const char* pString;
    void* pData;
  };
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
  Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
  Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
  bool GetMember(const char* name, Value* pval) const {
    return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
  }
  bool SetMember(const char* name, const Value& val) {
    return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
  }
  ObjectInterface* pObjectInterface;
  unsigned Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform
// Scaleform::GFx::Movie::CreateObject as the call site passes it (the map has no proven name for it).
extern void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* self, Scaleform::GFx::Value* pvalue, const char* className,
                          const Scaleform::GFx::Value* pargs, unsigned nargs);

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apDestVal, const char* apInputString);
}

class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char* apFileName, unsigned auiMode, unsigned auiBufferSize);
  virtual ~BSSystemFileStorage();
  bool IsGood() const;
  char storage[0x38];
};

class TESFile {
public:
  bool GetChecked() const;
};
class TESDataHandler {
public:
  TESFile* GetListFile(const char* pname);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

extern char* BSstristr(char* apString1, const char* apString2);

// CreationClubPluginUtility::GetManifestFilepath and GetPluginFilesFromManifest, by address because their string
// arguments are declared with the constructing stand-in above.
extern void CreationClubPluginUtility_GetManifestFilepath(Scaleform::GFx::Value& arModDataObj, BSFixedStringObject& arManifestFile);
extern void CreationClubPluginUtility_GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedStringObject>& aPluginFiles);

namespace BSPlatform {
// One Creation Club entry as this function reads it; offsets from the listing, names from the keys they feed.
class BSCreation {
public:
  bool bUnknown00;
  bool bOwned;
  bool bIsBundle;
  BSStringT<char> strTitle;
  char pad18[0x10];
  BSStringT<char> strAuthor;
  char pad38[0x10];
  BSStringT<char> strThumbnailURL;
  unsigned __int64 uiThumbnailSize;
  char pad60[0x38];
  BSStringT<char> strContentId;
  char padA8[0x30];
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  bool bOnSale;
  unsigned __int64 uiNormalPrice;
  unsigned __int64 uiPrice;
};
}  // namespace BSPlatform

// The Creation Club menu's root object and its map of mod entries by content id.
extern Scaleform::GFx::Value CreationClub_ManagerObj;
extern Scaleform::GFx::Value CreationClub_CreationDataMap;

namespace CreationClub {
void AddCreationInfoToMap(const BSPlatform::BSCreation& arModInfo);
}

// src: PC_PDB_2019 0x140b4df00
void CreationClub::AddCreationInfoToMap(const BSPlatform::BSCreation& arModInfo) {
  using Scaleform::GFx::Value;
  Value newObject;
  Value newValue;
  if (!CreationClub_CreationDataMap.GetMember(arModInfo.strContentId.c_str(), &newObject)) {
    Scaleform_GFx_Movie_CreateObject(CreationClub_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
    CreationClub_CreationDataMap.SetMember(arModInfo.strContentId.c_str(), newObject);
  }
  char strTitle[260];
  memset(strTitle, 0, sizeof(strTitle));
  strcpy_s(strTitle, sizeof(strTitle), arModInfo.strTitle.c_str());
  char* pPlatformTag = BSstristr(strTitle, " [PS4]");
  if (!pPlatformTag)
    pPlatformTag = BSstristr(strTitle, " [XB1]");
  if (pPlatformTag)
    *pPlatformTag = 0;
  newObject.SetMember("IsBundle", Value(arModInfo.bIsBundle));
  UIUtils::CreateManagedString(*CreationClub_ManagerObj.GetMovie(), &newValue, strTitle);
  newObject.SetMember("text", newValue);
  UIUtils::CreateManagedString(*CreationClub_ManagerObj.GetMovie(), &newValue, arModInfo.strAuthor.c_str());
  newObject.SetMember("author", newValue);
  UIUtils::CreateManagedString(*CreationClub_ManagerObj.GetMovie(), &newValue, arModInfo.strContentId.c_str());
  newObject.SetMember("contentId", newValue);
  newObject.SetMember("imageTextureName", newValue);
  newObject.SetMember("projectId", Value(arModInfo.iProjectId));
  newObject.SetMember("branchId", Value(arModInfo.iBranchId));
  newObject.SetMember("version", Value(arModInfo.iVersion));
  newObject.SetMember("fileSizeDisplay", Value(static_cast<double>(arModInfo.uiFileSize)));
  newObject.SetMember("fileSizeUpper", Value(static_cast<unsigned>(arModInfo.uiFileSize >> 32)));
  newObject.SetMember("fileSizeLower", Value(static_cast<unsigned>(arModInfo.uiFileSize)));
  if (!newObject.GetMember("imageLoadState", &newValue)) {
    newObject.SetMember("imageLoadState", Value(0.0));
    newObject.SetMember("thumbnailURL", Value(arModInfo.strThumbnailURL.c_str()));
    newObject.SetMember("thumbnailSize", Value(static_cast<double>(arModInfo.uiThumbnailSize)));
  }
  newObject.SetMember("owned", Value(arModInfo.bOwned));
  newObject.SetMember("onSale", Value(arModInfo.bOnSale));
  newObject.SetMember("price", Value(static_cast<double>(arModInfo.uiPrice)));
  newObject.SetMember("normalPrice", Value(static_cast<double>(arModInfo.uiNormalPrice)));
  BSFixedStringObject strmanifestName;
  CreationClubPluginUtility_GetManifestFilepath(newObject, strmanifestName);
  BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
  if (manifestFile.IsGood()) {
    newObject.SetMember("downloaded", Value(true));
    BSScrapArray<BSFixedStringObject> pluginFiles;
    CreationClubPluginUtility_GetPluginFilesFromManifest(manifestFile, pluginFiles);
    for (BSFixedStringObject* pFile = pluginFiles.begin(), *pEnd = pluginFiles.end(); pFile != pEnd; ++pFile) {
      TESFile* pListFile = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pFile->QString());
      if (pListFile && pListFile->GetChecked())
        newObject.SetMember("installed", Value(true));
    }
  } else {
    newObject.SetMember("downloaded", Value(false));
    newObject.SetMember("installed", Value(false));
  }
}
}   // namespace ns_CreationClub_AddCreationInfoToMap
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b4ea40  game/interface/menus/CreationClubMenu.cpp:3004
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_GetCreationDetails {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsNull() const { return GetType() == VT_Null; }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT& operator=(const BSStringT& other)
    {
        Set(other.c_str(), 0);
        return *this;
    }
    const C* c_str() const { return pString ? pString : ""; }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // A Creation Club item from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x110 bytes)
    class BSCreation {
    public:
        // src: PC_PDB_2019 (bound names)
        BSCreation();
        BSCreation& operator=(const BSCreation& other);
        uint64_t pad00[0x22];
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t GetCreationAsync(const char* contentId, std::function<void (BNetResult, uint64_t, const BSCreation&)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kGetCreation = 0xc,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a creation for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetCreationRequest();
        BSString creationId;               // +20
        BSPlatform::BSCreation creation;   // +30
    };

    // src: PC_PDB_2019 (bound names)
    void BnetCreationCallbackFn(BSPlatform::BNetResult result, uint64_t handle, const BSPlatform::BSCreation& creation);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void GetCreationDetails(const BSString& contentId);
}

// Asks Bethesda.net for the details of a creation, keeping its id for the answer.  src: PC_PDB_2019 0x140b4ea40
void CreationClub::GetCreationDetails(const BSString& contentId)
{
    uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetCreationAsync(contentId.c_str(), BnetCreationCallbackFn);
    if (handle != (uint64_t)-1) {
        GetCreationRequest* request = new GetCreationRequest(kGetCreation, handle);
        AddAsyncRequest_NoCreate(request);
        if (request) {
            request->creationId = contentId;
        }
    }
}
}   // namespace ns_CreationClub_GetCreationDetails
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4eb30  game/interface/menus/CreationClubMenu.cpp:1575
namespace ns_CreationClub_UpdateCreationCredits {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;
// The credits last shown.  src: reasoned
extern int32_t CreationClub_Credits;
// The time left for the credits animation.  src: reasoned
extern float CreationClub_fSteamPollDurationTimer;
// The length of the credits animation.  src: reasoned
extern const float fSteamPollDuration_uValue_str;

namespace CreationClub {
// CreationClub::UpdateCreationCredits  // src: modding community (Buffout 4 PDB)
void UpdateCreationCredits(int32_t credits);

// Shows a new credit balance; a rise starts the credits animation.  src: modding community (Buffout 4 PDB)
void UpdateCreationCredits(int32_t aiInt32)
{
    if (aiInt32 > CreationClub_Credits) {
        CreationClub_fSteamPollDurationTimer = fSteamPollDuration_uValue_str;
    }
    CreationClub_Credits = aiInt32;
    CreationClub_ManagerObj.SetMember("Credits", Scaleform::GFx::Value(static_cast<double>(aiInt32)));
}
}
}   // namespace ns_CreationClub_UpdateCreationCredits

// @f4 0x140b4ebd0  game/interface/menus/CreationClubMenu.cpp:1589
namespace ns_CreationClub_OpenCreditPurchase {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;
// The credits last shown.  src: reasoned
extern int32_t CreationClub_Credits;
// The time left for the credits animation.  src: reasoned
extern float CreationClub_fSteamPollDurationTimer;

namespace CreationClub {
// CreationClub::OpenCreditPurchase  // src: modding community (Buffout 4 PDB)
void OpenCreditPurchase();

// Leaves the credit screen of the movie, passing the credits, when the movie is there.
void OpenCreditPurchase()
{
    if (!CreationClub_ManagerObj.IsNull()) {
        Scaleform::GFx::Value credits(CreationClub_Credits);
        CreationClub_ManagerObj.Invoke("OnExitCreditScreen", 0, &credits, 1);
    }
}
}
}   // namespace ns_CreationClub_OpenCreditPurchase

// @f4 0x140b4ec70  game/interface/menus/CreationClubMenu.cpp:1614
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_PopulateEULA {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform

// The game's helpers for Scaleform values.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* GetString() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes; the id,
    // title and text the menu reads)
    class BSLegalDocument {
    public:
        int id;               // +00
        BSString title;       // +08
        uint64_t pad18[4];
        const char* text;     // +38
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t, const BSTArray<BSLegalDocument>&)> LegalDocsCallback;
        // src: PC_PDB_2019 (bound name)
        uint64_t GetLegalDocumentsListAsync(bool flag, LegalDocsCallback callback);
    };
}
// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kGetLegalDocuments = 5,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : _ID(handle), _Type(type), _Result(0x145), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        int _Result;
        const char* _AffectedContentID;
    };

    // The menu's movie root, its login movie, the legal documents and the EULA state.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;
    extern Scaleform::GFx::Value CreationClub_LoginObj;
    extern BSTArray<BSPlatform::BSLegalDocument> CreationClub_LegalDocsA;
    extern bool CreationClub_bNeedEula;
    extern bool CreationClub_bAutoAcceptEula;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    void GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList);
    void DoStandardLogin(bool gotoQuickAccount);
    void EnterEulaScreen();
    void PopulateEULA(bool ignoreSizeZero);
}

// Asks Bethesda.net for the legal documents when the menu has none, otherwise fills the EULA pages with them and
// moves on to the EULA screen (or to the login when the user came from it).  src: PC_PDB_2019 0x140b4ec70
void CreationClub::PopulateEULA(bool ignoreSizeZero)
{
    if (!CreationClub_LegalDocsA.size && !ignoreSizeZero) {
        ShowSpinnerText("$Loading EULA...");
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetLegalDocumentsListAsync(true, GetLegalDocsCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kGetLegalDocuments, handle));
        }
        CreationClub_bNeedEula = false;
    } else {
        Scaleform::GFx::Value EULAArray;
        Scaleform::GFx::Value login;   // never used; the game builds and frees it too
        CreationClub_LoginObj.GetMember("EULAPagesA", &EULAArray);
        EULAArray.RemoveElements(0);
        for (BSTArray<BSPlatform::BSLegalDocument>::iterator it = CreationClub_LegalDocsA.begin(), end = CreationClub_LegalDocsA.end();
             it != end; ++it) {
            Scaleform::GFx::Value newEULAPage;
            Scaleform::GFx::Value tempVal;
            CreationClub_ManagerObj.pObjectInterface->pMovieRoot->CreateObject(&newEULAPage, 0, 0, 0);
            UIUtils::CreateManagedString(*CreationClub_ManagerObj.pObjectInterface->pMovieRoot, &tempVal, it->text ? it->text : "");
            newEULAPage.SetMember("text", tempVal);
            UIUtils::CreateManagedString(*CreationClub_ManagerObj.pObjectInterface->pMovieRoot, &tempVal, it->title.GetString());
            newEULAPage.SetMember("title", tempVal);
            newEULAPage.SetMember("id", Scaleform::GFx::Value(it->id));
            EULAArray.PushBack(newEULAPage);
        }
        if (CreationClub_bAutoAcceptEula) {
            DoStandardLogin(true);
        } else {
            EnterEulaScreen();
        }
    }
}
}   // namespace ns_CreationClub_PopulateEULA
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4f120  game/interface/menus/CreationClubMenu.cpp:1677
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_AcceptLegalDocument {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline


// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t AcceptLegalDocumentAsync(int document, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kAcceptLegalDocument = 0x10,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a number for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle) : AsyncModRequest(type, handle) {}
        virtual ~GetIntRequest();
        int value;
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void AcceptLegalDocument(int aiLegalDocIndex);
}

// Tells Bethesda.net that the user accepted a legal document, keeping the document's index for the answer.
// src: PC_PDB_2019 0x140b4f120
void CreationClub::AcceptLegalDocument(int aiLegalDocIndex)
{
    uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->AcceptLegalDocumentAsync(aiLegalDocIndex, StandardBnetCallbackFn);
    GetIntRequest* request;
    if (handle == (uint64_t)-1) {
        request = 0;
    } else {
        request = new GetIntRequest(kAcceptLegalDocument, handle);
        AddAsyncRequest_NoCreate(request);
    }
    request->value = aiLegalDocIndex;
}
}   // namespace ns_CreationClub_AcceptLegalDocument
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4f7d0  game/interface/menus/CreationClubMenu.cpp:2811
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_LoadThumbnail {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, uint64_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t DownloadImageAsync(const char* url, unsigned char* buffer, uint64_t size,
            std::function<void (BNetResult, uint64_t)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kDownloadImage = 14,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // A request for an image.  src: PC_PDB_2019 (struct name); layout src: reasoned (the inlined constructor)
    struct DownloadImageRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadImageRequest(const char* contentId)
            : AsyncModRequest(kDownloadImage, 0, contentId), buffer(0), size(0), pad3C(0)
        {
        }
        virtual ~DownloadImageRequest();
        BSString textureName;   // +20
        unsigned char* buffer;  // +30
        unsigned int size;      // +38
        unsigned int pad3C;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); value src: reasoned
        enum USAGE {
            kInUse = 1,
        };
        uint8_t pad00[0x18];
        USAGE _Usage;               // +18
        unsigned int _UserCount;    // +1C
        unsigned int _CurrAge;      // +20
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void LoadThumbnail(Scaleform::GFx::Value& arDataObj);
}

// Shows a creation's thumbnail: reuses the texture when it is already downloaded, otherwise starts the download.
// src: PC_PDB_2019 0x140b4f7d0
void CreationClub::LoadThumbnail(Scaleform::GFx::Value& arDataObj)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value imageNameVal;
    Scaleform::GFx::Value thumbnailURLVal;
    Scaleform::GFx::Value thumbnailSizeVal;
    if (arDataObj.GetMember("contentId", &contentIdVal) && arDataObj.GetMember("thumbnailURL", &thumbnailURLVal)
        && arDataObj.GetMember("thumbnailSize", &thumbnailSizeVal)) {
        DownloadedTextureData* texture;
        if (arDataObj.GetMember("imageTextureName", &imageNameVal)
            && (texture = GetDownloadedTexture(imageNameVal.GetString())) != 0) {
            ++texture->_UserCount;
            texture->_Usage = DownloadedTextureData::kInUse;
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2.0));
        } else {
            DownloadImageRequest* request = new DownloadImageRequest(contentIdVal.GetString());
            request->textureName.Set(imageNameVal.GetString(), 0);
            request->size = (unsigned int)thumbnailSizeVal.GetNumber();
            request->buffer = new unsigned char[(size_t)thumbnailSizeVal.GetNumber()];
            request->_ID = BSTSingletonSDMBase_pinstanceS_BSPlatform->DownloadImageAsync(thumbnailURLVal.GetString(), request->buffer,
                (unsigned int)thumbnailSizeVal.GetNumber(), StandardBnetCallbackFn);
            AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1.0));
        }
    }
}
}   // namespace ns_CreationClub_LoadThumbnail
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4fb70  game/interface/menus/CreationClubMenu.cpp:2848
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_LoadGalleryImage {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, uint64_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t DownloadImageAsync(const char* url, unsigned char* buffer, uint64_t size,
            std::function<void (BNetResult, uint64_t)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kDownloadImage = 14,
        kDownloadGalleryImage = 15,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // A request for an image.  src: PC_PDB_2019 (struct name); layout src: reasoned (the inlined constructor)
    struct DownloadImageRequest : AsyncModRequest {
        DownloadImageRequest(ASYNC_REQUEST_TYPE type, const char* contentId)
            : AsyncModRequest(type, 0, contentId), buffer(0), size(0), pad3C(0)
        {
        }
        virtual ~DownloadImageRequest();
        BSString textureName;   // +20
        unsigned char* buffer;  // +30
        unsigned int size;      // +38
        unsigned int pad3C;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); value src: reasoned
        enum USAGE {
            kInUse = 1,
        };
        uint8_t pad00[0x18];
        USAGE _Usage;               // +18
        unsigned int _UserCount;    // +1C
        unsigned int _CurrAge;      // +20
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void LoadGalleryImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId);
}

// Shows one of a creation's gallery images: reuses the texture when it is already downloaded, otherwise starts the
// download.  src: PC_PDB_2019 0x140b4fb70
void CreationClub::LoadGalleryImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId)
{
    Scaleform::GFx::Value imageNameVal;
    Scaleform::GFx::Value imageURLVal;
    Scaleform::GFx::Value imageSizeVal;
    if (arDataObj.GetMember("imageURL", &imageURLVal) && arDataObj.GetMember("imageSize", &imageSizeVal)) {
        DownloadedTextureData* texture;
        if (arDataObj.GetMember("imageTextureName", &imageNameVal)
            && (texture = GetDownloadedTexture(imageNameVal.GetString())) != 0) {
            ++texture->_UserCount;
            texture->_Usage = DownloadedTextureData::kInUse;
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2.0));
        } else {
            DownloadImageRequest* request = new DownloadImageRequest(kDownloadGalleryImage, astrContentId);
            request->textureName.Set(imageNameVal.GetString(), 0);
            request->size = (unsigned int)imageSizeVal.GetNumber();
            request->buffer = new unsigned char[request->size];
            request->_ID = BSTSingletonSDMBase_pinstanceS_BSPlatform->DownloadImageAsync(imageURLVal.GetString(), request->buffer, request->size,
                StandardBnetCallbackFn);
            AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1.0));
        }
    }
}
}   // namespace ns_CreationClub_LoadGalleryImage
#pragma pop_macro("SF_INLINE")

// @f4 0x140b50010  game/interface/menus/CreationClubMenu.cpp:3014
namespace ns_CreationClub_HandleStorePurchasesComplete {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;
// The credits last shown.  src: reasoned
extern int32_t CreationClub_Credits;
// The time left for the credits animation.  src: reasoned
extern float CreationClub_fSteamPollDurationTimer;

namespace CreationClub {
// CreationClub::HandleStorePurchasesComplete  // src: modding community (Buffout 4 PDB)
void HandleStorePurchasesComplete();

// Leaves the credit screen of the movie and stops the credits animation.
void HandleStorePurchasesComplete()
{
    Scaleform::GFx::Value credits(CreationClub_Credits);
    CreationClub_ManagerObj.Invoke("OnExitCreditScreen", 0, &credits, 1);
    CreationClub_fSteamPollDurationTimer = 0.0f;
}
}
}   // namespace ns_CreationClub_HandleStorePurchasesComplete

// @f4 0x140b500b0  game/interface/menus/CreationClubMenu.cpp:3030
namespace ns_CreationClub_OpenStoreDialog {
// src: PC_PDB_2019 0x140b500b0
class ISteamFriends
{
public:
    virtual void GetPersonaName(); virtual void SetPersonaName(); virtual void GetPersonaState(); virtual void GetFriendCount();
    virtual void GetFriendByIndex(); virtual void GetFriendRelationship(); virtual void GetFriendPersonaState(); virtual void GetFriendPersonaName();
    virtual void GetFriendGamePlayed(); virtual void GetFriendPersonaNameHistory(); virtual void GetFriendSteamLevel(); virtual void GetPlayerNickname();
    virtual void GetFriendsGroupCount(); virtual void GetFriendsGroupIDByIndex(); virtual void GetFriendsGroupName(); virtual void GetFriendsGroupMembersCount();
    virtual void GetFriendsGroupMembersList(); virtual void HasFriend(); virtual void GetClanCount(); virtual void GetClanByIndex();
    virtual void GetClanName(); virtual void GetClanTag(); virtual void GetClanActivityCounts(); virtual void DownloadClanActivityCounts();
    virtual void GetFriendCountFromSource(); virtual void GetFriendFromSourceByIndex(); virtual void IsUserInSource(); virtual void SetInGameVoiceSpeaking();
    virtual void ActivateGameOverlay(); virtual void ActivateGameOverlayToUser(); virtual void ActivateGameOverlayToWebPage();
    virtual void ActivateGameOverlayToStore(unsigned int nAppID, int eFlag); // slot 31
};
extern "C" __declspec(dllimport) ISteamFriends* SteamFriends();

namespace BSPlatform { namespace Steam { unsigned int QCcPackAppId(); } }

namespace Scaleform { namespace GFx {
class Value
{
public:
    enum ValueType { VT_Int = 3, VT_DisplayObject = 0x0a, VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f };
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* pmethodName, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, pmethodName, pargs, nargs, IsDisplayObject());
    }
    ObjectInterface* pObjectInterface; // +0x00
    unsigned int Type;                 // +0x08
    union
    {
        int IValue;
        void* pData;
    } mValue;                          // +0x10
    unsigned __int64 DataAux;          // +0x18
};
} }

extern const char str_OnExitCreditScreen[]; // "OnExitCreditScreen"
extern int CreationClub_Credits;                    // credits balance
extern Scaleform::GFx::Value CreationClub_ManagerObj;  // credit screen movie object

namespace CreationClub {

void OpenStoreDialog()
{
    if (SteamFriends())
    {
        SteamFriends()->ActivateGameOverlayToStore(BSPlatform::Steam::QCcPackAppId(), 0);
    }
    else
    {
        Scaleform::GFx::Value credits(CreationClub_Credits);
        CreationClub_ManagerObj.Invoke(str_OnExitCreditScreen, &credits, 1);
    }
}

}
}   // namespace ns_CreationClub_OpenStoreDialog

// @f4 0x140b50190  game/interface/menus/CreationClubMenu.cpp:3098
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_PollStoreDialog {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// The engine's dynamic array.  src: PC_PDB_2019 (class name)

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> StringList;
        // src: PC_PDB_2019 (bound names)
        uint64_t GetCreationClubCategoriesListAsync(std::function<void (BNetResult, uint64_t, const StringList&)> callback);
        uint64_t GetWalletBalanceAsync(std::function<void (BNetResult, uint64_t, int)> callback);
    };
}

// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the request type each
    // one makes)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequest6 = 6,
        kRequest7 = 7,
        kRequest8 = 8,
        kCategorySearch = 9,
        kRequest10 = 10,
        kRequest11 = 11,
        kRequest12 = 12,
        kBundleChildren = 13,
        kRequest14 = 14,
        kRequest15 = 15,
        kRequest16 = 16,
        kRequest17 = 17,
        kDownloadCreation = 18,
        kRequest19 = 19,
        kRequest20 = 20,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // The requests that keep more for their answer.  src: PC_PDB_2019 (struct names); layouts src: reasoned (sizes
    // from the allocations)
    struct CategorySearchRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        CategorySearchRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~CategorySearchRequest();
        uint64_t pad20[4];
    };
    struct BundleChildrenRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        BundleChildrenRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~BundleChildrenRequest();
        uint64_t pad20[0x24];
    };
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~GetCreationRequest();
        uint64_t pad20[0x24];
    };
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetIntRequest();
        int value;
    };
    struct SavedGFxValueRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
    struct StringStringRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        StringStringRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~StringStringRequest();
        BSString first;    // +20
        BSString second;   // +30
    };
    struct DownloadCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~DownloadCreationRequest();
        BSString path;     // +20
    };

    // How long the store dialog has been polled, the time since the last poll, and the limits of both.
    // src: reasoned
    extern float CreationClub_fSteamPollDurationTimer;
    extern float CreationClub_fSteamPollIntervalTimer;
    extern float fSteamPollDuration_uValue_str;
    extern float fSteamPollInterval_uValue_str;

    // src: PC_PDB_2019 (bound names)
    void BnetInt32CallbackFn(BSPlatform::BNetResult result, uint64_t handle, int value);
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
    void PollStoreDialog();
}

// The time of the last frame.  src: reasoned
extern float appTimer_fDelta;

// CreationClub::AddAsyncRequest (src: PC_PDB_2019 0x140b54b80), written out here so the compiler can inline it as
// the game's build did; marked inline so that this file defines only the function being matched.
// Makes the request object that fits the request type and adds it to the pending requests; null when Bethesda.net
// did not start the request.  src: PC_PDB_2019 0x140b54b80
inline CreationClub::AsyncModRequest* CreationClub::AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent)
{
    if (aID == (uint64_t)-1) {
        return 0;
    }
    AsyncModRequest* request;
    switch (aType) {
    case kCategorySearch:
        request = new CategorySearchRequest(aType, aID, aAffectedContent);
        break;
    case kBundleChildren:
        request = new BundleChildrenRequest(aType, aID, aAffectedContent);
        break;
    case kRequest10:
    case kRequest11:
    case kRequest12:
    case kRequest19:
        request = new GetCreationRequest(aType, aID, aAffectedContent);
        break;
    case kRequest8:
    case kRequest16:
    case kRequest20:
        request = new GetIntRequest(aType, aID, aAffectedContent);
        break;
    case kRequest6:
        request = new SavedGFxValueRequest(aType, aID, Scaleform::GFx::Value(aAffectedContent), 0);
        break;
    case kRequest17:
        request = new StringStringRequest(aType, aID, aAffectedContent);
        break;
    case kDownloadCreation:
        request = new DownloadCreationRequest(aType, aID, aAffectedContent);
        break;
    default:
        request = new AsyncModRequest(aType, aID, aAffectedContent);
        break;
    }
    AddAsyncRequest_NoCreate(request);
    return request;
}

// While the store dialog is open (up to a time limit), asks Bethesda.net for the wallet balance at a fixed interval.
// src: PC_PDB_2019 0x140b50190
void CreationClub::PollStoreDialog()
{
    if (!(CreationClub_fSteamPollDurationTimer >= fSteamPollDuration_uValue_str)) {
        CreationClub_fSteamPollIntervalTimer += appTimer_fDelta;
        if (CreationClub_fSteamPollIntervalTimer >= fSteamPollInterval_uValue_str) {
            CreationClub_fSteamPollDurationTimer += CreationClub_fSteamPollIntervalTimer;
            CreationClub_fSteamPollIntervalTimer = 0.0f;
            AddAsyncRequest(kRequest8, BSTSingletonSDMBase_pinstanceS_BSPlatform->GetWalletBalanceAsync(BnetInt32CallbackFn), 0);
        }
    }
}
}   // namespace ns_CreationClub_PollStoreDialog
#pragma pop_macro("SF_INLINE")

// @f4 0x140b50290  game/interface/menus/CreationClubMenu.cpp:3192
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_QueueCreationDownload {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A movie value kept on the heap.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    GFxValue(const Scaleform::GFx::Value& value) : Scaleform::GFx::Value(value) {}
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's bundle entries, and the entries waiting to download.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_CreationDataMap;
    extern BSTArray<GFxValue*> CreationClub_QueuedDownloads;

    // src: PC_PDB_2019 (bound name)
    void QueueCreationDownload(Scaleform::GFx::Value& arCreation);
}

// Queues the creation for download unless it is already downloading: resets its progress (and its bundle's) and
// keeps a copy of its entry.  src: PC_PDB_2019 0x140b50290
void CreationClub::QueueCreationDownload(Scaleform::GFx::Value& arCreation)
{
    Scaleform::GFx::Value downloadProgress;
    if (!arCreation.GetMember("downloadProgress", &downloadProgress) || !downloadProgress.IsUInt()) {
        Scaleform::GFx::Value owner;
        if (arCreation.GetMember("bundleDownloadOwnerID", &owner)) {
            CreationClub_CreationDataMap.GetMember(owner.GetString(), &owner);
            owner.SetMember("downloadProgress", Scaleform::GFx::Value(0.0));
        }
        arCreation.SetMember("downloadProgress", Scaleform::GFx::Value(0.0));
        CreationClub_QueuedDownloads.Add(new GFxValue(arCreation));
    }
}
}   // namespace ns_CreationClub_QueueCreationDownload
#pragma pop_macro("SF_INLINE")

// @f4 0x140b509d0  game/interface/menus/CreationClubMenu.cpp:3209
namespace ns_CreationClub_DownloadCreation {
struct Movie;
struct Value;
struct ObjectInterface;
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const Value*, bool);
struct ObjectInterface { void* methods; Movie* movie; };
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, Value*, void*);

struct Value {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Int = 3, StringType = 6, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        int32_t signedInteger;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    Value() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, Value& result) const {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* name, Value& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, Type() == DisplayObject);
    }
    void Release() {
        if (IsManaged()) Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
};

class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint32_t length;
    FixedStringBuffer260() : text(0), length(0) {}
    const char* Get() const { return text ? text : ""; }
};
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
namespace BSPlatform { enum BNetResult : int; }
typedef std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> DownloadCallback;
void CreationClub_DownloadCallbackFn(BSPlatform::BNetResult, uint64_t, const char*);
struct ModService;
extern ModService* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern const char* CreationClub_strCKMDownloadFolder;
uint64_t BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync(ModService*, const char*, int32_t, int32_t, const char*, uint64_t, DownloadCallback);

void BSFixedString_ctor(FixedString*);
void BSFixedString_dtor(FixedString*);
const char* BSFixedString_QString(FixedString*);
void CreationClubPluginUtility_GetManifestFilepath(Value*, FixedString*);
void CreationClub_DoDeleteCreation(Value*);
int BSSystemFile_DeleteFileA(const char*);
void* AllocateDefaultAlignedBytes(size_t);

namespace CreationClub {
struct Request {
    virtual ~Request();
    uint64_t id;
    uint32_t kind, status;
    const char* content;
    Request(uint64_t requestID, uint32_t requestKind, const char* contentID) :
        id(requestID), kind(requestKind), status(325), content(contentID) {}
};
struct DynamicString { char* data; uint16_t length, capacity; DynamicString() : data(0), length(0), capacity(0) {} };
class DownloadCreationRequest : public Request {
public:
    DynamicString filename;
    virtual ~DownloadCreationRequest();
    DownloadCreationRequest(uint64_t requestID, const char* contentID) :
        Request(requestID, 18, contentID) {}
};
}
void CreationClub_AddAsyncRequest_NoCreate(CreationClub::Request*);
void CreationClub_DownloadCreation(Value* mod) {
    Value isSubscribeSyncingVal;
    mod->Get("subscribeSyncing", isSubscribeSyncingVal);
    if (isSubscribeSyncingVal.Type() != Value::Boolean || !isSubscribeSyncingVal.data.boolean) {
        Value contentIdVal, projectIdVal, branchIdVal, fileSizeUpperVal, fileSizeLowerVal;
        mod->Get("contentId", contentIdVal);
        mod->Get("projectId", projectIdVal);
        mod->Get("branchId", branchIdVal);
        mod->Get("fileSizeUpper", fileSizeUpperVal);
        mod->Get("fileSizeLower", fileSizeLowerVal);
        uint64_t size = (static_cast<uint64_t>(fileSizeUpperVal.data.integer) << 32) | fileSizeLowerVal.data.integer;
        if (contentIdVal.Type() == Value::StringType &&
            projectIdVal.Type() == Value::Int && projectIdVal.data.signedInteger > -1 &&
            branchIdVal.Type() == Value::Int && branchIdVal.data.signedInteger > -1 && size) {
            FixedString path;
            BSFixedString_ctor(&path);
            Value localVersion;
            if (mod->Get("localVersion", localVersion)) {
                Value undefinedVal;
                CreationClubPluginUtility_GetManifestFilepath(mod, &path);
                CreationClub_DoDeleteCreation(mod);
                BSSystemFile_DeleteFileA(BSFixedString_QString(&path));
                mod->Set("localVersion", undefinedVal);
                undefinedVal.Release();
            }
            FixedStringBuffer260 strPath;
            FormatFixedString260(&strPath, "%s%s-%d.ckm", CreationClub_strCKMDownloadFolder ? CreationClub_strCKMDownloadFolder : "", contentIdVal.String(), branchIdVal.data.signedInteger);
            const char* contentID = contentIdVal.String();
            uint64_t id = BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, contentIdVal.String(), projectIdVal.data.signedInteger,
                branchIdVal.data.signedInteger, strPath.Get(), size, CreationClub_DownloadCallbackFn);
            if (id != ~uint64_t(0)) {
                void* storage = AllocateDefaultAlignedBytes(sizeof(CreationClub::DownloadCreationRequest));
                CreationClub_AddAsyncRequest_NoCreate(storage ? new(storage) CreationClub::DownloadCreationRequest(id,contentID) : 0);
            }
            strPath.text = 0;
            localVersion.Clear();
            BSFixedString_dtor(&path);
        }
        fileSizeLowerVal.Clear();
        fileSizeUpperVal.Clear();
        branchIdVal.Clear();
        projectIdVal.Clear();
        contentIdVal.Clear();
    }
    isSubscribeSyncingVal.Clear();
}
}   // namespace ns_CreationClub_DownloadCreation

// @f4 0x140b50ea0  game/interface/menus/CreationClubMenu.cpp:3260
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_DoDeleteCreation {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

// The system's file calls.  src: PC_PDB_2019 (class name)
class BSSystemFile {
public:
    // The result of a file call.  src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kErrorNone = 0,
    };
    // BSSystemFile::DeleteFile (named DeleteFileA by the Windows header's macro, as in the game).  src: PC_PDB_2019
    // (bound name)
    static ErrorCode DeleteFileA(const char* path);
};

// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    bool SortAndLoadPluginsFromPluginsFile(bool load);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The Creation Club's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace CreationClubPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void DeleteFilesUsingManifest(const char* manifestPath);
}

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's movie root and two update states.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;
    extern bool CreationClub_bDeletingMod;
    extern bool CreationClub_bChangedPluginOrder;

    // src: PC_PDB_2019 (bound names)
    void UninstallCreation_NoUpdate(Scaleform::GFx::Value& entry);
    void PopulateLibraryPluginList();
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& entry);
    void DoDeleteCreation(Scaleform::GFx::Value& arModEntry);
}

// Uninstalls the creation, deletes its files and manifest, reloads the plugins and marks the entry as not downloaded.
// src: PC_PDB_2019 0x140b50ea0
void CreationClub::DoDeleteCreation(Scaleform::GFx::Value& arModEntry)
{
    CreationClub_bDeletingMod = true;
    CreationClub_bChangedPluginOrder = true;
    UninstallCreation_NoUpdate(arModEntry);
    BSFixedString strmanifestName;
    CreationClubPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
    CreationClubPluginUtility::DeleteFilesUsingManifest(strmanifestName.QString());
    PopulateLibraryPluginList();
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->SortAndLoadPluginsFromPluginsFile(true);
    CreationClub_bChangedPluginOrder = true;
    BSSystemFile::DeleteFileA(strmanifestName.QString());
    Scaleform::GFx::Value localVersionVal;
    if (arModEntry.GetMember("localVersion", &localVersionVal) && localVersionVal.IsInt()) {
        RemoveFromNeedsUpdateCategory(arModEntry);
    }
    Scaleform::GFx::Value undefinedVal;
    arModEntry.SetMember("downloaded", Scaleform::GFx::Value(false));
    arModEntry.SetMember("installed", Scaleform::GFx::Value(false));
    arModEntry.SetMember("localVersion", undefinedVal);
    CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
}
}   // namespace ns_CreationClub_DoDeleteCreation
#pragma pop_macro("SF_INLINE")

// @f4 0x140b51830  game/interface/menus/CreationClubMenu.cpp:3388
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_RemoveFromNeedsUpdateCategory {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return (Type & VTC_TypeMask) == VT_Boolean; }
    bool IsString() const { return (Type & VTC_TypeMask) == VT_String; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The menu's data categories and its root movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_CreationCategoryArray;
extern Scaleform::GFx::Value CreationClub_ManagerObj;

namespace CreationClub {
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod);
}

// Takes the mod out of the "needs update" category's entries and tells the movie the categories changed.
// src: PC_PDB_2019 0x140b51830
void CreationClub::RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value entryArray;
    Scaleform::GFx::Value categoryObj;
    Scaleform::GFx::Value entryObj;
    Scaleform::GFx::Value matchContentIdObj;
    Scaleform::GFx::Value currContentIdObj;
    CreationClub_CreationCategoryArray.GetElement(1, &categoryObj);
    categoryObj.GetMember("entries", &entryArray);
    arModEntry.GetMember("contentId", &matchContentIdObj);
    uint32_t found = (uint32_t)-1;
    uint32_t count = entryArray.GetArraySize();
    for (uint32_t i = 0; found == (uint32_t)-1 && i < count; ++i) {
        entryArray.GetElement(i, &entryObj);
        entryObj.GetMember("contentId", &currContentIdObj);
        if (currContentIdObj.GetString() == matchContentIdObj.GetString()) {
            found = i;
        }
    }
    if (found != (uint32_t)-1) {
        entryArray.RemoveElement(found);
    }
    Scaleform::GFx::Value categoryVal(1u);
    CreationClub_ManagerObj.Invoke("onDataCategoryUpdate", 0, &categoryVal, 1);
}
}   // namespace ns_CreationClub_RemoveFromNeedsUpdateCategory
#pragma pop_macro("SF_INLINE")

// @f4 0x140b51ae0  game/interface/menus/CreationClubMenu.cpp:3418
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_PopulateLibraryPluginList {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A string kept in a fixed buffer of 260 characters: BSStringT<char,260,FixedLengthMemoryManagementPol> in the
// game's source (src: PC_PDB_2019), named here as the shared symbol map binds it.  src: modding community (Buffout 4
// PDB); layout src: reasoned (the string pointer and its lengths after the buffer)
class FixedStringBuffer260 {
public:
    FixedStringBuffer260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* GetString() const { return pString ? pString : ""; }
    char buffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF (src: PC_PDB_2019 0x140046b70) and BSsprintf
// (src: PC_PDB_2019 0x1400431d0), under the names the shared symbol map binds.  src: modding community (Buffout 4 PDB)
int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the root folder's text)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x44c];
    char rootPath[260];   // +44C
};

namespace BSSystemFile {
    // The result of a file system call.  src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kErrorNone = 0,
    };
}

// A folder being read.  src: PC_PDB_2019 (class name); layout src: reasoned (the find data at +110, the state at
// +254)
class BSSystemDir {
public:
    // src: PC_PDB_2019 (bound names)
    ~BSSystemDir();
    BSSystemFile::ErrorCode NextEntry(bool& done);
    uint8_t pad000[0x110];
    unsigned int fileAttributes;   // +110
    uint8_t pad114[0x28];
    char fileName[260];            // +13C
    uint8_t pad240[0x14];
    BSSystemFile::ErrorCode state; // +254
};
// The files of a folder.  src: modding community (Buffout 4 PDB: the name the shared symbol map binds for the
// BSSystemDir constructor, src: PC_PDB_2019 0x141b56a10)
class FileList : public BSSystemDir {
public:
    FileList(const char* path);
};

// What a visitor returns.  src: reasoned
enum VisitResult {
    kVisitStop = 0,
    kVisitContinue = 1,
};

// The menu's movie values.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;
extern Scaleform::GFx::Value CreationClub_LibraryPluginArray;
// The Creation Club folder's name.  src: reasoned
extern const char* sCreationsDownloadDirectory_uValue_str;

// The menu's two folder lambdas, written as classes named after their types (lambda types cannot be named); each
// calls its out-of-line body.  src: PC_PDB_2019 (class names)
struct _lambda_4cc1b7ebbb233c6074adad8e271d6326_ {
    bool* captured;
    VisitResult operator()(const char* path) { return CreationClubMenu_lambda_4cc1b7eb_operator_call(path); }
    // _lambda_4cc1b7ebbb233c6074adad8e271d6326_::operator()  // src: PC_PDB_2019 0x140b56fc0
    VisitResult CreationClubMenu_lambda_4cc1b7eb_operator_call(const char* path);
};
struct _lambda_b1f9f1be5bfa667e5816c3fc5490d7a8_ {
    char* captured;
    VisitResult operator()(const char* path) { return CreationClubMenu_lambda_b1f9f1be_operator_call(path); }
    // _lambda_b1f9f1be5bfa667e5816c3fc5490d7a8_::operator()  // src: PC_PDB_2019 0x140b57310
    VisitResult CreationClubMenu_lambda_b1f9f1be_operator_call(const char* path);
};

namespace CreationClub {
    void PopulateLibraryPluginList();
}

// Fills the library list with the plugins of the data folder and the Creation Club folder, then tells the movie.
// src: PC_PDB_2019 0x140b51ae0
void CreationClub::PopulateLibraryPluginList()
{
    CreationClub_LibraryPluginArray.RemoveElements(0);
    FixedStringBuffer260 strPath;
    FormatFixedString260(&strPath, "%sdata", BSGameDataSystemUtility::QInstance().rootPath);
    // Captured by the data folder lambda.  src: reasoned
    bool getFileIndex;
    {
        _lambda_4cc1b7ebbb233c6074adad8e271d6326_ dataVisitor = { &getFileIndex };
        VisitResult result = kVisitContinue;
        const char* path = strPath.GetString();
        FileList list(path);
        if (list.state == BSSystemFile::kErrorNone) {
        bool done = false;
        while (result == kVisitContinue && !done && list.state == BSSystemFile::kErrorNone) {
            if (list.NextEntry(done) == BSSystemFile::kErrorNone && !done && (list.fileAttributes & 0x2a0)) {
                char filePath[260];
                FormatTextBuffer(filePath, 260, "%s/%s", path, list.fileName);
                result = dataVisitor(filePath);
            }
        }
        }
    }
    char strcontentId[260] = "";
    const char* ccFolder = sCreationsDownloadDirectory_uValue_str;
    FormatFixedString260(&strPath, "%s%s", BSGameDataSystemUtility::QInstance().rootPath, ccFolder);
    {
        _lambda_b1f9f1be5bfa667e5816c3fc5490d7a8_ ccVisitor = { strcontentId };
        VisitResult result = kVisitContinue;
        const char* path = strPath.GetString();
        FileList list(path);
        if (list.state == BSSystemFile::kErrorNone) {
        bool done = false;
        while (result == kVisitContinue && !done && list.state == BSSystemFile::kErrorNone) {
            if (list.NextEntry(done) == BSSystemFile::kErrorNone && !done && (list.fileAttributes & 0x2a0)) {
                char filePath[260];
                FormatTextBuffer(filePath, 260, "%s/%s", path, list.fileName);
                result = ccVisitor(filePath);
            }
        }
        }
    }
    CreationClub_ManagerObj.Invoke("onLibraryArrayChange", 0, 0, 0);
}
}   // namespace ns_CreationClub_PopulateLibraryPluginList
#pragma pop_macro("SF_INLINE")

// @f4 0x140b54b80  game/interface/menus/CreationClubMenu.cpp:849
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_AddAsyncRequest {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };
}

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the request type each
    // one makes)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequest6 = 6,
        kRequest7 = 7,
        kRequest8 = 8,
        kCategorySearch = 9,
        kRequest10 = 10,
        kRequest11 = 11,
        kRequest12 = 12,
        kBundleChildren = 13,
        kRequest14 = 14,
        kRequest15 = 15,
        kRequest16 = 16,
        kRequest17 = 17,
        kDownloadCreation = 18,
        kRequest19 = 19,
        kRequest20 = 20,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // The requests that keep more for their answer.  src: PC_PDB_2019 (struct names); layouts src: reasoned (sizes
    // from the allocations)
    struct CategorySearchRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        CategorySearchRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~CategorySearchRequest();
        uint64_t pad20[4];
    };
    struct BundleChildrenRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        BundleChildrenRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~BundleChildrenRequest();
        uint64_t pad20[0x24];
    };
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~GetCreationRequest();
        uint64_t pad20[0x24];
    };
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetIntRequest();
        int value;
    };
    struct SavedGFxValueRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
    struct StringStringRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        StringStringRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~StringStringRequest();
        BSString first;    // +20
        BSString second;   // +30
    };
    struct DownloadCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~DownloadCreationRequest();
        BSString path;     // +20
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
}

// Makes the request object that fits the request type and adds it to the pending requests; null when Bethesda.net
// did not start the request.  src: PC_PDB_2019 0x140b54b80
CreationClub::AsyncModRequest* CreationClub::AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent)
{
    if (aID == (uint64_t)-1) {
        return 0;
    }
    AsyncModRequest* request;
    switch (aType) {
    case kCategorySearch:
        request = new CategorySearchRequest(aType, aID, aAffectedContent);
        break;
    case kBundleChildren:
        request = new BundleChildrenRequest(aType, aID, aAffectedContent);
        break;
    case kRequest10:
    case kRequest11:
    case kRequest12:
    case kRequest19:
        request = new GetCreationRequest(aType, aID, aAffectedContent);
        break;
    case kRequest8:
    case kRequest16:
    case kRequest20:
        request = new GetIntRequest(aType, aID, aAffectedContent);
        break;
    case kRequest6:
        request = new SavedGFxValueRequest(aType, aID, Scaleform::GFx::Value(aAffectedContent), 0);
        break;
    case kRequest17:
        request = new StringStringRequest(aType, aID, aAffectedContent);
        break;
    case kDownloadCreation:
        request = new DownloadCreationRequest(aType, aID, aAffectedContent);
        break;
    default:
        request = new AsyncModRequest(aType, aID, aAffectedContent);
        break;
    }
    AddAsyncRequest_NoCreate(request);
    return request;
}
}   // namespace ns_CreationClub_AddAsyncRequest
#pragma pop_macro("SF_INLINE")

// @f4 0x140b54f60  game/interface/menus/CreationClubMenu.cpp:1521
namespace ns_CreationClubMenu_lambda_102b55c0_operator_call {
void* AllocateDefaultAlignedBytes(size_t size);

namespace Scaleform {
namespace GFx {

// src: RTTI
// Movie value: interface, type flags and payload.
class Value {
public:
    // src: RTTI
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* value, bool isDisplayObject) const;
        void ObjectRelease(Value* value, void* object);
    };

    Value() : objectInterface(0), type(0) {}
    ~Value()
    {
        if (HasManagedPayload())
            objectInterface->ObjectRelease(this, data);
    }

    bool HasManagedPayload() const { return (type >> 6) & 1; }
    bool IsDisplayObjectType() const { return (type & 0x8f) == 10; }
    bool FindMember(const char* name, Value* value) const
    {
        return objectInterface->GetMember(data, name, value, IsDisplayObjectType());
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
enum BNetResult {
};
class BSCreation;
}  // namespace BSPlatform

void CreationClub_BnetCreationCallbackFn(BSPlatform::BNetResult result, uint64_t handle, const BSPlatform::BSCreation& creation);

// std::function storage holding a plain function pointer callback.
struct CreationCallback {
    const void* const* vtable;
    void (*function)(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&);
    void* unused;
    CreationCallback* impl;
};

extern const void* std_Func_impl_vftable_Callable_fun_BSPlatform_BSCreation[];

struct BNetService {
    uint64_t BSPlatform_BSBethesdaPlatform_GetCreationAsync(const char* name, CreationCallback* callback);
};

extern BNetService* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern Scaleform::GFx::Value CreationClub_CreationDataMap;

// Creation record embedded in the request; built by its own constructor.
struct CreationInfo {
    void BSPlatform_BSCreation_ctor();

    uint64_t unk00[0x21];
};

extern const void* CreationClub_GetCreationRequest_vftable[];
// The ".manifest" extension text.
extern const char str_manifest[];

struct RequestState {
    void Clear()
    {
        unk00 = 0;
        unk08 = 0;
    }

    uint64_t unk00;
    uint32_t unk08;
};

namespace CreationClub {

// src: RTTI
struct GetCreationRequest {
    const void* const* vtable;
    uint64_t handle;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    RequestState state;
    CreationInfo info;
    int32_t creationId;
};

}  // namespace CreationClub

void CreationClub_AddAsyncRequest_NoCreate(CreationClub::GetCreationRequest* request);

// Copies length characters of source into the buffer as a terminated string.
inline void CopyString(char* buffer, const char* source, size_t length)
{
    strncpy_s(buffer, length + 1, source, length);
}

// Closure of the per-file visitor: name buffer and the "request sent" flag.
struct ManifestVisitor {
    char* buffer;
    bool* requested;

    int CreationClubMenu_lambda_102b55c0_operator_call(const char* path) const;
};

// For "<name>-<id>.manifest" files without a matching movie member, requests the creation.
int ManifestVisitor::CreationClubMenu_lambda_102b55c0_operator_call(const char* apFilePath) const
{
    Scaleform::GFx::Value modDataObj;
    const char* name = strrchr(apFilePath, '/') + 1;
    const char* dash = strchr(name, '-');
    const char* extension = strrchr(apFilePath, '.');
    buffer[0] = '\0';
    if (dash && extension && _stricmp(extension, str_manifest) == 0) {
        CopyString(buffer, name, dash - name);
        if (!CreationClub_CreationDataMap.FindMember(buffer, &modDataObj)) {
            CreationCallback callback;
            callback.vtable = std_Func_impl_vftable_Callable_fun_BSPlatform_BSCreation;
            callback.function = CreationClub_BnetCreationCallbackFn;
            callback.impl = &callback;
            uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->BSPlatform_BSBethesdaPlatform_GetCreationAsync(buffer, &callback);
            if (handle != static_cast<uint64_t>(-1)) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(CreationClub::GetCreationRequest));
                CreationClub::GetCreationRequest* request;
                if (memory) {
                    request = static_cast<CreationClub::GetCreationRequest*>(memory);
                    request->handle = handle;
                    request->unk10 = 0x13;
                    request->unk14 = 0x145;
                    request->unk18 = 0;
                    request->vtable = CreationClub_GetCreationRequest_vftable;
                    request->state.Clear();
                    request->info.BSPlatform_BSCreation_ctor();
                } else {
                    request = 0;
                }
                CreationClub_AddAsyncRequest_NoCreate(request);
                if (request) {
                    CopyString(buffer, dash + 1, extension - dash - 1);
                    request->creationId = atoi(buffer);
                }
            }
            *requested = true;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CreationClubMenu_lambda_102b55c0_operator_call

// @f4 0x140b551f0  game/interface/menus/CreationClubMenu.cpp:1599
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_PurchaseMod {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsNull() const { return GetType() == VT_Null; }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT& operator=(const BSStringT& other)
    {
        Set(other.c_str(), 0);
        return *this;
    }
    const C* c_str() const { return pString ? pString : ""; }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // A Creation Club item from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x110 bytes)
    class BSCreation {
    public:
        // src: PC_PDB_2019 (bound names)
        BSCreation();
        BSCreation& operator=(const BSCreation& other);
        uint64_t pad00[0x22];
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t PurchaseCreationAsync(const BSCreation& creation, std::function<void (BNetResult, uint64_t)> callback);
    };
}

// The platform singleton and the sound of a purchase.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern const char* sCClubPurchaseSoundFile_uValue_str;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kPurchaseCreation = 0xa,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a creation for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetCreationRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetCreationRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetCreationRequest();
        BSString creationId;               // +20
        BSPlatform::BSCreation creation;   // +30
    };

    // The menu's movie root and the creation shown.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;
    extern BSPlatform::BSCreation CreationClub_CurrentCreation;

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void PurchaseMod(BSString& arPurchaseMod);
}

// Buys the creation shown in the menu, keeping its id and details for the answer.  src: PC_PDB_2019 0x140b551f0
void CreationClub::PurchaseMod(BSString& arPurchaseMod)
{
    if (!CreationClub_ManagerObj.IsUndefined() && !CreationClub_ManagerObj.IsNull()) {
        UIUtils::PlayMenuSound(sCClubPurchaseSoundFile_uValue_str);
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->PurchaseCreationAsync(CreationClub_CurrentCreation, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            GetCreationRequest* request = new GetCreationRequest(kPurchaseCreation, handle);
            AddAsyncRequest_NoCreate(request);
            if (request) {
                request->creationId = arPurchaseMod;
                request->creation = CreationClub_CurrentCreation;
            }
        }
    }
}
}   // namespace ns_CreationClub_PurchaseMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b553f0  game/interface/menus/CreationClubMenu.cpp:1748
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_CleanupRequests {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform



// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void CancelRequest(uint64_t aID);
    };
}
// The Bethesda.net service object.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// A movie value kept on the heap.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t _ID;
    };

    // The menu's locks, request lists and saved values.  src: reasoned
    extern BSReadWriteLock CreationClub_AsyncLogLock;
    extern BSReadWriteLock CreationClub_LoadImageLock;
    extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> CreationClub_PendingRequests;
    extern BSTArray<GFxValue*> CreationClub_QueuedDownloads;
    extern BSTArray<const char*> CreationClub_PendingImageLoads;

    // src: PC_PDB_2019 (bound name)
    void CleanupRequests();
}

// Cancels the pending requests, then frees every request and saved value.  src: PC_PDB_2019 0x140b553f0
void CreationClub::CleanupRequests()
{
    CreationClub_AsyncLogLock.LockForWrite();
    CreationClub_LoadImageLock.LockForWrite();
    for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_AsyncRequestLog.begin(), end = CreationClub_AsyncRequestLog.end(); it != end; ++it) {
        BSTSingletonSDMBase_pinstanceS_BSPlatform->CancelRequest((*it)->_ID);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_AsyncRequestLog.begin(), end = CreationClub_AsyncRequestLog.end(); it != end; ++it) {
        delete *it;
    }
    CreationClub_AsyncRequestLog.clear();
    for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_PendingRequests.begin(), end = CreationClub_PendingRequests.end(); it != end; ++it) {
        delete *it;
    }
    CreationClub_PendingRequests.clear();
    for (BSTArray<GFxValue*>::iterator it = CreationClub_QueuedDownloads.begin(), end = CreationClub_QueuedDownloads.end(); it != end; ++it) {
        delete *it;
    }
    CreationClub_QueuedDownloads.clear();
    CreationClub_PendingImageLoads.clear();
    CreationClub_LoadImageLock.UnlockWrite();
    CreationClub_AsyncLogLock.UnlockWrite();
}
}   // namespace ns_CreationClub_CleanupRequests
#pragma pop_macro("SF_INLINE")

// @f4 0x140b55890  game/interface/menus/CreationClubMenu.cpp:1833
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_WaitingOnAsyncTask {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// A position in a BSTArray.  src: PC_PDB_2019 (class name; the game passes it by address, so it has a copy
// constructor)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t result;
        const char* contentId;
    };

    // The pending requests, the requests not sent yet, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> CreationClub_PendingRequests;
    extern BSReadWriteLock CreationClub_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    bool WaitingOnAsyncTask(ASYNC_REQUEST_TYPE aType);
}

// Whether a request of the given type is pending or queued.  src: PC_PDB_2019 0x140b55890
bool CreationClub::WaitingOnAsyncTask(ASYNC_REQUEST_TYPE aType)
{
    CreationClub_AsyncLogLock.LockForRead();
    bool found = false;
    for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_AsyncRequestLog.begin(); !found && it != CreationClub_AsyncRequestLog.end(); ++it) {
        found = *it && (*it)->type == aType;
    }
    for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_PendingRequests.begin(); !found && it != CreationClub_PendingRequests.end(); ++it) {
        found = *it && (*it)->type == aType;
    }
    CreationClub_AsyncLogLock.UnlockRead();
    return found;
}
}   // namespace ns_CreationClub_WaitingOnAsyncTask
#pragma pop_macro("SF_INLINE")

// @f4 0x140b56b80  game/interface/menus/CreationClubMenu.cpp:2742
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_HandleQueuedActions {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return data ? data : ""; }
    C* data;
    uint16_t size;
    uint16_t capacity;
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kFinishInit = 0,
        kPopulateData = 1,
        kClose = 2,
        kTextEntered = 3,
        kInitDone = 4,
    };

    // The queued actions, the menu's movie root, the text the user typed and three menu states.  src: reasoned
    extern uint32_t CreationClub_QueuedActions;
    extern Scaleform::GFx::Value CreationClub_LoginObj;
    extern BSStringT<char, -1, DynamicMemoryManagementPol> CreationClub_strEnteredText;
    extern bool CreationClub_bIsClosing;
    extern bool CreationClub_bDeletingMod;
    extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    extern bool Main_bGameDataLoaded;

    // src: PC_PDB_2019 (bound names)
    void FinishInitCreationClubMenu();
    void CloseCreationClub();
    void PopulateCCData();
    void HandleQueuedActions();
}

// Runs the actions queued for the menu: finishing its start, closing it, filling it with data, and passing on the
// text typed on the virtual keyboard.  src: PC_PDB_2019 0x140b56b80
void CreationClub::HandleQueuedActions()
{
    if ((((CreationClub_QueuedActions >> kFinishInit) & 1) ? true : false) && !(((CreationClub_QueuedActions >> kInitDone) & 1) ? true : false) && BSTSingletonSDMBase_pinstanceS_TESDataHandler && Main_bGameDataLoaded) {
        FinishInitCreationClubMenu();
    }
    if ((((CreationClub_QueuedActions >> kClose) & 1) ? true : false) && Main_bGameDataLoaded && !CreationClub_bDeletingMod) {
        CreationClub_bIsClosing = true;
        CloseCreationClub();
    }
    if ((((CreationClub_QueuedActions >> kPopulateData) & 1) ? true : false) && BSTSingletonSDMBase_pinstanceS_TESDataHandler && Main_bGameDataLoaded) {
        PopulateCCData();
    }
    if (((CreationClub_QueuedActions >> kTextEntered) & 1) ? true : false) {
        Scaleform::GFx::Value enteredTextVal(CreationClub_strEnteredText.c_str());
        CreationClub_LoginObj.Invoke("onVKBTextEntered", 0, &enteredTextVal, 1);
        CreationClub_QueuedActions &= ~(1u << kTextEntered);
    }
}
}   // namespace ns_CreationClub_HandleQueuedActions
#pragma pop_macro("SF_INLINE")

// @f4 0x140b56cf0  game/interface/menus/CreationClubMenu.cpp:2973
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_UnregisterImage {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// A position in a BSTArray.  src: PC_PDB_2019 (class name; the game passes it by address, so it has a copy
// constructor)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

namespace BSPlatform {
    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void CancelRequest(uint64_t handle);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoadThumbnail = 0xe,
        kLoadImage = 0xf,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t result;
        const char* contentId;
    };

    // A request for an image.  src: reasoned (the state at +0x3c)
    struct ImageRequest : AsyncModRequest {
        uint8_t pad20[0x1c];
        uint32_t state;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name); layout src: reasoned
    class DownloadedTextureData {
    public:
        uint8_t pad00[0x18];
        uint32_t state;      // +18
        uint32_t refCount;   // +1C
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
    extern BSReadWriteLock CreationClub_AsyncLogLock;

    // src: PC_PDB_2019 (bound names)
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void UnregisterImage(Scaleform::GFx::Value& arDataObj);
}

// Drops one use of an image's texture, and cancels the download of that image if one is waiting.
// src: PC_PDB_2019 0x140b56cf0
void CreationClub::UnregisterImage(Scaleform::GFx::Value& arDataObj)
{
    Scaleform::GFx::Value imageNameVal;
    arDataObj.GetMember("imageTextureName", &imageNameVal);
    if (imageNameVal.IsString()) {
        DownloadedTextureData* texture = GetDownloadedTexture(imageNameVal.GetString());
        if (texture) {
            if (texture->refCount) {
                --texture->refCount;
            }
            if (texture->refCount == 0) {
                texture->state = 2;
            }
        }
        CreationClub_AsyncLogLock.LockForWrite();
        bool found = false;
        for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_AsyncRequestLog.begin(); !found && it != CreationClub_AsyncRequestLog.end(); ++it) {
            if ((*it)->type == kLoadThumbnail || (*it)->type == kLoadImage) {
                if (!_stricmp((*it)->contentId, imageNameVal.GetString())) {
                    BSTSingletonSDMBase_pinstanceS_BSPlatform->CancelRequest((*it)->handle);
                    found = true;
                    static_cast<ImageRequest*>(*it)->state = 4;
                }
            }
        }
        CreationClub_AsyncLogLock.UnlockWrite();
    }
}
}   // namespace ns_CreationClub_UnregisterImage
#pragma pop_macro("SF_INLINE")

// @f4 0x140b56fc0  game/interface/menus/CreationClubMenu.cpp:3440
namespace ns_CreationClubMenu_lambda_4cc1b7eb_operator_call {
namespace Scaleform
{
namespace GFx
{
class Movie;

class Value
{
public:
    enum ValueType
    {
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
        VT_ManagedBit = 0x40,
        VT_ConvertBit = 0x80,
        VT_TypeMask = VT_ConvertBit | 0x0f
    };

    class ObjectInterface
    {
    public:
        virtual ~ObjectInterface();

        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool PushBack(void* pdata, const Value& value);
        void ObjectRelease(Value* val, void* pobj);

        Movie* pMovieRoot;
    };

    union ValueUnion
    {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VT_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class TESFile
{
public:
    bool GetChecked() const;
};

class TESDataHandler
{
public:
    TESFile* GetListFile(const char* apFileName);
    unsigned __int64 GetModFileSize(const char* apFileName);
};

namespace UIUtils
{
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString);
}

class BSGameDataSystemUtility
{
public:
    static bool IsDLCMasterOrCCFile(const char* apFileName);
};

const char* BSstristr(const char* apString, const char* apSubString);
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName,
                   const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char* pBaseESMName;
extern Scaleform::GFx::Value CreationClub_LibraryPluginArray;

struct CreationClubMenuAddFileFunctor
{
    int operator()(const char* apFilePath) const;
};

// src: PC_PDB_2019 0x140b56fc0
int CreationClubMenuAddFileFunctor::operator()(const char* apFilePath) const
{
    const char* fileName = strrchr(apFilePath, '/') + 1;
    const char* extension = strrchr(apFilePath, '.');
    Scaleform::GFx::Value newTextObj;
    Scaleform::GFx::Value newTitleObj;
    if (extension && *extension
        && (!_stricmp(extension, ".ESM") || !_stricmp(extension, ".ESP") || !_stricmp(extension, ".ESL"))
        && !BSstristr(fileName, pBaseESMName) && !BSGameDataSystemUtility::IsDLCMasterOrCCFile(fileName))
    {
        TESFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(fileName);
        Scaleform_GFx_Movie_CreateObject(CreationClub_LibraryPluginArray.pObjectInterface->pMovieRoot, &newTextObj, 0, 0, 0);
        UIUtils::CreateManagedString(*CreationClub_LibraryPluginArray.pObjectInterface->pMovieRoot, &newTitleObj, fileName);
        newTextObj.SetMember("text", newTitleObj);
        newTextObj.SetMember("filename", newTitleObj);
        newTextObj.SetMember("fileSizeDisplay", Scaleform::GFx::Value((double)BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetModFileSize(fileName)));
        newTextObj.SetMember("checked", Scaleform::GFx::Value(file->GetChecked()));
        unsigned int sortIndex = 0;
        bool found = false;
        for (BSSimpleList<TESFile*>* entry = (BSSimpleList<TESFile*>*)(BSTSingletonSDMBase_pinstanceS_TESDataHandler + 0xfb0); !found && entry;
             entry = entry->m_pkNext)
        {
            if (entry->m_item == file)
                found = true;
            else
                ++sortIndex;
        }
        newTextObj.SetMember("sortIndex", Scaleform::GFx::Value(sortIndex));
        CreationClub_LibraryPluginArray.PushBack(newTextObj);
    }
    newTitleObj.SetUndefined();
    return 1;
}
}   // namespace ns_CreationClubMenu_lambda_4cc1b7eb_operator_call

// @f4 0x140b57310  game/interface/menus/CreationClubMenu.cpp:3472
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CreationClubMenu_lambda_b1f9f1be_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, kit flag-only Q5: destructor and QString)
class BSFixedString
{
public:
    ~BSFixedString();
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator)
template <class TIterElem>
class BSTArrayConstIterator
{
    template <class TArrItem, class TArrAlloc>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const TIterElem& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const TIterElem* apItem) : pCurrent(apItem) {}

    const TIterElem* pCurrent;
};


// src: PDB 1.10.155 (class template BSTArray: kit BSTArray_inst.h omits Clear/destructor/iterator bodies)
template <class TArrElem, class TArrAlloc>
class BSTArray : protected TArrAlloc, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<TArrElem> begin()
    {
        return BSTArrayIterator<TArrElem>(size == 0 ? 0 : static_cast<TArrElem*>(this->QBuffer()));
    }
    BSTArrayIterator<TArrElem> end()
    {
        return BSTArrayIterator<TArrElem>(size == 0 ? 0 : static_cast<TArrElem*>(this->QBuffer()) + size);
    }

    void Clear(bool abFreeMemory)
    {
        TArrElem* pElement = static_cast<TArrElem*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~TArrElem();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray: base BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace Scaleform
{
// src: PDB 1.10.155 (class template NewOverrideBase)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
class MovieImpl;

// src: PDB 1.10.155 (class Value: the enumerations, the nested class ObjectInterface, the member union ValueUnion, the
// members, the constructor, the destructor, GetType, IsDisplayObject, GetMember and ReleaseManagedValue); the library forces
// GetType, IsDisplayObject, GetMember and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease, GetMember and pMovieRoot)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}
        // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* apValue, void* apData);
        // src: PC_PDB_2019 0x1420a8060
        bool GetMember(void* apData, const char* apName, Value* apMember, bool abDisplayObject) const;

    protected:
        MovieImpl* pMovieRoot;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool GetMember(const char* apName, Value* apMember) const
    {
        return pObjectInterface->GetMember(mValue.pData, apName, apMember, IsDisplayObject());
    }

protected:
    // src: PDB 1.10.155 (the member union of the script value)
    union ValueUnion
    {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}
// src: PDB 1.10.155 (class BSSystemFile: the enumerations AccessMode and OpenMode with the enumerators used)
class BSSystemFile
{
public:
    enum AccessMode
    {
        AM_RDONLY = 0
    };

    enum OpenMode
    {
        OM_NONE = 0
    };
};

// src: PDB 1.10.155 (class BSSystemFileStorage: constructor, destructor, IsGood, layout)
class BSSystemFileStorage
{
public:
    // src: PC_PDB_2019 0x141b62a60
    BSSystemFileStorage(const char* apPath, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode);
    // src: PC_PDB_2019 0x141b62ae0
    virtual ~BSSystemFileStorage();

    // src: PC_PDB_2019 0x141b62b10
    bool IsGood() const;

private:
    unsigned char gap0008[0x30];
};

namespace CreationClubPluginUtility
{
    // src: PC_PDB_2019 0x140b4b130
    void GetPluginFilesFromManifest(const BSSystemFileStorage& arFile, BSScrapArray<BSFixedString>& arFilesOut);
}

namespace CreationClub
{
    // src: PC_PDB_2019 0x140b51d80
    void AddCreationDataToPluginArray(const char* apPluginName, Scaleform::GFx::Value& arDataObj);
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// Mod library Scaleform::GFx::Value object with no shared-map name (src: PDB 1.10.155)
extern Scaleform::GFx::Value CreationClub_CreationDataMap;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_b1f9f1be5bfa667e5816c3fc5490d7a8
{
public:
    BSContainer::ForEachResult operator()(const char* apFilePath) const;

    char (&strcontentId)[260];
};

// src: PDB 1.10.155 0x140b57310 (the lambda's call operator)
BSContainer::ForEachResult lambda_b1f9f1be5bfa667e5816c3fc5490d7a8::operator()(const char* apFilePath) const
{
    Scaleform::GFx::Value modDataObj;
    const char* pFileName = strrchr(apFilePath, '/') + 1;
    const char* pDash = strrchr(pFileName, '-');
    const char* pExt = strrchr(apFilePath, '.');
    if (pDash && pExt && _stricmp(pExt, ".manifest") == 0)
    {
        strncpy_s(strcontentId, static_cast<size_t>((pDash - pFileName) + 1), pFileName, static_cast<size_t>(pDash - pFileName));
        if (CreationClub_CreationDataMap.GetMember(strcontentId, &modDataObj))
        {
            BSSystemFileStorage manifestFile(apFilePath, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE);
            if (manifestFile.IsGood())
            {
                BSScrapArray<BSFixedString> pluginFiles;
                CreationClubPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
                for (BSTArrayIterator<BSFixedString> iter = pluginFiles.begin(), iterEnd = pluginFiles.end(); iter != iterEnd; ++iter)
                {
                    CreationClub::AddCreationDataToPluginArray((*iter).QString(), modDataObj);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CreationClubMenu_lambda_b1f9f1be_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b58700  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_056534fd {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}


namespace FilePathUtilities {
bool Join(const char *apPath, const char *apName, BSStaticStringT<MAX_PATH> &arResult);
}

int BSsprintf(char *apBuffer, size_t auiBufferSize, const char *apFormat, ...);

class BSSystemFile {
public:
  enum ErrorCode { kErrorNone = 0 };
  static ErrorCode DeleteFile(const char *apPath);
};

class CreationClubMenu;

// The lambda CreationClubMenu passes in: it captures the menu and deletes the creation files (*.ckm) it is
// given. It is passed by value (8 bytes), so it lives in its home slot across the loop.
struct DeleteCreationFile {
  CreationClubMenu *pMenu;

  BSContainer::ForEachResult operator()(const char *apPath) const {
    const char *pExtension = strrchr(apPath, '.');
    if (pExtension && _stricmp(pExtension, ".ckm") == 0)
      BSSystemFile::DeleteFile(apPath);
    return BSContainer::kContinue;
  }
};

class BSSystemDir {
public:
  BSSystemDir(const char *apPath);
  ~BSSystemDir();
  BSSystemFile::ErrorCode NextEntry(bool &abCompleted);

  static BSContainer::ForEachResult ForEachFile(const char *apPath,
                                                  DeleteCreationFile arFunctor,
                                                  bool abRecurse);

  char DirPath_[260];
  void *Handle_;
  WIN32_FIND_DATAA FindData_;
  bool bFirstFile;
  BSSystemFile::ErrorCode eLastError;
  unsigned __int64 uiEntryPos;
};

// src: PC_PDB_2019 0x140b58700 (BSSystemDir::ForEachFile<lambda>, instantiated for CreationClubMenu)
BSContainer::ForEachResult BSSystemDir::ForEachFile(const char *apPath,
                                                      DeleteCreationFile arFunctor,
                                                      bool abRecurse) {
  BSContainer::ForEachResult result = BSContainer::kContinue;
  BSSystemDir systemDir(apPath);
  if (systemDir.eLastError == BSSystemFile::kErrorNone) {
    bool bcompleted = false;
    while (result == BSContainer::kContinue && !bcompleted &&
           systemDir.eLastError == BSSystemFile::kErrorNone) {
      if (systemDir.NextEntry(bcompleted) == BSSystemFile::kErrorNone && !bcompleted) {
        const bool bIsDirectory = (systemDir.FindData_.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (bIsDirectory && abRecurse) {
          if (_stricmp(systemDir.FindData_.cFileName, ".") != 0 &&
              _stricmp(systemDir.FindData_.cFileName, "..") != 0) {
            BSStaticStringT<MAX_PATH> pathToCheck;
            FilePathUtilities::Join(apPath, systemDir.FindData_.cFileName, pathToCheck);
            result = ForEachFile(pathToCheck.c_str(), arFunctor, true);
          }
        } else if (systemDir.FindData_.dwFileAttributes &
                   (FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_NORMAL | FILE_ATTRIBUTE_SPARSE_FILE)) {
          char pfullPath[MAX_PATH];
          BSsprintf(pfullPath, MAX_PATH, "%s/%s", apPath, systemDir.FindData_.cFileName);
          result = arFunctor(pfullPath);
        }
      }
    }
  }
  return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_056534fd

// @f4 0x140b59bb0  bscore/BSTArray.inl:102
namespace ns_BSTArray_ctor_BSStringT_char_1_CreationClubMenu {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);


// The engine's string.  src: PC_PDB_2019 0x140b59bb0 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT(const BSStringT& aCopy) : pString(nullptr), sLen(0), sMaxLen(0) { Set(aCopy.c_str(), 0); }

    const T* c_str() const { return pString ? pString : ""; }
    bool Set(const T* apString, size_t aMaxLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x140b59bb0
template <class T, class Allocator>
class BSTArray {
public:
    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x140b59bb0
    BSTArray* BSTArray_ctor_BSStringT_char_1_CreationClubMenu(const BSTArray& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::BSTArray_ctor_BSStringT_char_1_CreationClubMenu(const BSTArray& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_ctor_BSStringT_char_1_CreationClubMenu

// @f4 0x140b5a7a0  game/interface/menus/CreationClubMenu.cpp:670
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_SavedGFxValueRequest_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a movie value for its answer.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SavedGFxValueRequest : AsyncModRequest {
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
}

// Makes the request and keeps a copy of the movie value.  src: PC_PDB_2019 0x140b5a7a0
CreationClub::SavedGFxValueRequest::SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value,
                                                   const char* aAffectedContent)
    : AsyncModRequest(aType, aID, aAffectedContent), _Value(value)
{
}
}   // namespace ns_CreationClub_SavedGFxValueRequest_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b5b880  game/interface/menus/CreationClubMenu.cpp:671
namespace ns_CreationClub_SavedGFxValueRequest_dtor {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

namespace CreationClub {
// A request to the mod service that runs in the background.  src: RTTI
class AsyncModRequest {
public:
    virtual ~AsyncModRequest() {}

    uint8_t pad08[0x18];  // src: reasoned (the value starts at +0x20)
};

// A request that keeps a Scaleform value for its answer.  src: RTTI
class SavedGFxValueRequest : public AsyncModRequest {
public:
    virtual ~SavedGFxValueRequest();

    Scaleform::GFx::Value value;  // src: reasoned (+0x20)
};

// src: modding community (Buffout 4 PDB)
SavedGFxValueRequest::~SavedGFxValueRequest()
{
}
}
}   // namespace ns_CreationClub_SavedGFxValueRequest_dtor

// @f4 0x140b5ca50  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_CreationClubMenu {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The empty string.
extern const char str_empty[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A heap string: its text, length and capacity.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
class Unknown_String {
public:
    Unknown_String(const Unknown_String& other) : text(nullptr), length(0), capacity(0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(other.c_str(), 0);
    }

    const char* c_str() const { return text ? text : str_empty; }

    bool BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* string, uint64_t maxLength);

    char* text;
    uint16_t length;
    uint16_t capacity;
};

// A BSTArray of strings on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a copy of value and returns its index.
    // src: PC_PDB_2019 0x140b5ca50 (BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_Add_CreationClubMenu(const Unknown_String& value);
};

uint32_t Unknown_Array::BSTArray_Add_CreationClubMenu(const Unknown_String& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_String));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_String*>(data) + index) Unknown_String(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CreationClubMenu

// @f4 0x140b5d190  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class CreationClubMenu : public IMenu {
public:
    // CreationClubMenu::CreationClubMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    CreationClubMenu* CreationClubMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pCreationClubMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a CreationClubMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<CreationClubMenu, &g_pCreationClubMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x110);  // sizeof(CreationClubMenu)
    if (memory) {
        return static_cast<CreationClubMenu*>(memory)->CreationClubMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_CreateMenu

// @f4 0x140b5d3f0  game/interface/menus/CreationClubMenu.cpp:405
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_DownloadedTextureData_FreeTexture {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kUnused = 2,
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        void FreeTexture();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The movie object that holds the images by texture name.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_CreationDataMap;
}

// Frees the texture; when it was waiting to be freed, first marks its image in the movie as not loaded.
// src: PC_PDB_2019 0x140b5d3f0
void CreationClub::DownloadedTextureData::FreeTexture()
{
    if (_Usage == kUnused) {
        Scaleform::GFx::Value modDataObj;
        if (CreationClub_CreationDataMap.IsObject() && CreationClub_CreationDataMap.GetMember(_SFTexture.GetTextureName(), &modDataObj)) {
            modDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(0u));
        }
    }
    _Usage = kFreed;
    _UserCount = 0;
    _SFTexture.ReleaseTexture();
}
}   // namespace ns_CreationClub_DownloadedTextureData_FreeTexture
#pragma pop_macro("SF_INLINE")

// @f4 0x142a85bb0  game/interface/menus/CreationClubMenu.cpp:106
namespace ns_init_fSteamPollInterval {
// src: PC_PDB_2019 0x142a85bb0: fSteamPollInterval. One definition, two functions: its dynamic initializer 0x142a85bb0 and its atexit
// destructor 0x142bcd590.
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
}   // namespace ns_init_fSteamPollInterval

// @f4 0x142a85c60  game/interface/menus/CreationClubMenu.cpp:75
// src: PC_PDB_2019 0x142a85c60: sCClubCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a85c60 and its atexit
// destructor 0x142bcd5d0.
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");

// @f4 0x142a85cc0  game/interface/menus/CreationClubMenu.cpp:76
namespace ns_init_sCClubFocusSoundFile {
// src: PC_PDB_2019 0x142a85cc0: sCClubFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a85cc0 and its atexit
// destructor 0x142bcd610.
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
}   // namespace ns_init_sCClubFocusSoundFile

// @f4 0x142a85d20  game/interface/menus/CreationClubMenu.cpp:74
// src: PC_PDB_2019 0x142a85d20: sCClubOKSoundFile. One definition, two functions: its dynamic initializer 0x142a85d20 and its atexit
// destructor 0x142bcd650.
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");

// @f4 0x142a85d80  game/interface/menus/CreationClubMenu.cpp:79
namespace ns_init_sCClubPopupSoundFile {
// src: PC_PDB_2019 0x142a85d80: sCClubPopupSoundFile. One definition, two functions: its dynamic initializer 0x142a85d80 and its atexit
// destructor 0x142bcd690.
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
}   // namespace ns_init_sCClubPopupSoundFile

// @f4 0x142a85de0  game/interface/menus/CreationClubMenu.cpp:80
// src: PC_PDB_2019 0x142a85de0: sCClubPurchaseSoundFile. One definition, two functions: its dynamic initializer 0x142a85de0 and its atexit
// destructor 0x142bcd6d0.
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");

// @f4 0x142a85e40  game/interface/menus/CreationClubMenu.cpp:77
namespace ns_init_sCClubTabLeftSoundFile {
// src: PC_PDB_2019 0x142a85e40: sCClubTabLeftSoundFile. One definition, two functions: its dynamic initializer 0x142a85e40 and its atexit
// destructor 0x142bcd710.
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
}   // namespace ns_init_sCClubTabLeftSoundFile

// @f4 0x142a85ea0  game/interface/menus/CreationClubMenu.cpp:78
// src: PC_PDB_2019 0x142a85ea0: sCClubTabRightSoundFile. One definition, two functions: its dynamic initializer 0x142a85ea0 and its atexit
// destructor 0x142bcd750.
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");

// @f4 0x142a85f00  game/interface/menus/CreationClubMenu.cpp:69
namespace ns_init_sCreationsDownloadDirectory {
// src: PC_PDB_2019 0x142a85f00: sCreationsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a85f00 and its atexit
// destructor 0x142bcd790.
SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
}   // namespace ns_init_sCreationsDownloadDirectory

// @f4 0x142a85f60  game/interface/menus/CreationClubMenu.cpp:70
// src: PC_PDB_2019 0x142a85f60: sCreationsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a85f60 and its atexit
// destructor 0x142bcd7d0.
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");

// @f4 0x142bcd550
// src: PC_PDB_2019 0x142a85b40: fSteamPollDuration. One definition, two functions: its dynamic initializer 0x142a85b40 and its atexit
// destructor 0x142bcd550.
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);

// @f4 0x142bcd590
// src: PC_PDB_2019 0x142a85bb0: fSteamPollInterval. One definition, two functions: its dynamic initializer 0x142a85bb0 and its atexit
// destructor 0x142bcd590.
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);

// @f4 0x142bcd5d0
namespace ns_atexit_sCClubCancelSoundFile {
// src: PC_PDB_2019 0x142a85c60: sCClubCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a85c60 and its atexit
// destructor 0x142bcd5d0.
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
}   // namespace ns_atexit_sCClubCancelSoundFile

// @f4 0x142bcd610
// src: PC_PDB_2019 0x142a85cc0: sCClubFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a85cc0 and its atexit
// destructor 0x142bcd610.
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");

// @f4 0x142bcd650
namespace ns_atexit_sCClubOKSoundFile {
// src: PC_PDB_2019 0x142a85d20: sCClubOKSoundFile. One definition, two functions: its dynamic initializer 0x142a85d20 and its atexit
// destructor 0x142bcd650.
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
}   // namespace ns_atexit_sCClubOKSoundFile

// @f4 0x142bcd690
// src: PC_PDB_2019 0x142a85d80: sCClubPopupSoundFile. One definition, two functions: its dynamic initializer 0x142a85d80 and its atexit
// destructor 0x142bcd690.
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");

// @f4 0x142bcd6d0
namespace ns_atexit_sCClubPurchaseSoundFile {
// src: PC_PDB_2019 0x142a85de0: sCClubPurchaseSoundFile. One definition, two functions: its dynamic initializer 0x142a85de0 and its atexit
// destructor 0x142bcd6d0.
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");
}   // namespace ns_atexit_sCClubPurchaseSoundFile

// @f4 0x142bcd710
// src: PC_PDB_2019 0x142a85e40: sCClubTabLeftSoundFile. One definition, two functions: its dynamic initializer 0x142a85e40 and its atexit
// destructor 0x142bcd710.
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");

// @f4 0x142bcd750
namespace ns_atexit_sCClubTabRightSoundFile {
// src: PC_PDB_2019 0x142a85ea0: sCClubTabRightSoundFile. One definition, two functions: its dynamic initializer 0x142a85ea0 and its atexit
// destructor 0x142bcd750.
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
}   // namespace ns_atexit_sCClubTabRightSoundFile

// @f4 0x142bcd790
// src: PC_PDB_2019 0x142a85f00: sCreationsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a85f00 and its atexit
// destructor 0x142bcd790.
SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");

// @f4 0x142bcd7d0
namespace ns_atexit_sCreationsInstallDirectory {
// src: PC_PDB_2019 0x142a85f60: sCreationsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a85f60 and its atexit
// destructor 0x142bcd7d0.
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");
}   // namespace ns_atexit_sCreationsInstallDirectory
