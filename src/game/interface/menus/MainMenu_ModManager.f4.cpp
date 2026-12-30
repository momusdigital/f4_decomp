// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include "BSTArray.h"
#include "Setting.h"
#include <functional>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSScaleformExternalTexture.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSTArrayIterator.h"
#include "types/FileFinder.h"
#include "shared/BSSystemFile.h"
#include "types/ControlMap.h"
#include "enums/ModManager.h"

// @f4 0x140b64670  game/interface/menus/MainMenu_ModManager.cpp:113
namespace ns_ModManagerPluginUtility_GetPluginFilesFromManifest {
class BSFixedStringCS;

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedStringCS& arOther);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arOther);
    const char* QString() const;

private:
    void* pData;
};

void** AssignStringHandle(void** appHandle, const char* apString);

class BSFixedStringCS {
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pData, apString);
        return *this;
    }

private:
    void* pData;
};

extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
extern const char str_empty[];
extern void atexit_BSFixedStringCS_QEmptyString_empty();

inline const BSFixedStringCS& BSFixedStringCS::QEmptyString()
{
    // Q14: Use the shared empty string, its initialization guard, and its exit callback.
    if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(str_empty);
        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    return BSFixedStringCS_QEmptyString_empty;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& arItem);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess };
enum SeekMode { kBegin };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aOffset, BSStorageDefs::SeekMode aMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t aSize, unsigned char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t aSize, const unsigned char* apBuffer);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&value));
        arValue = T();
        if (result == BSStorageDefs::kSuccess)
            arValue = value;
        return result;
    }

    __forceinline BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool aShortLength) const
    {
        uint32_t length;
        BSStorageDefs::ErrorCode result;
        if (aShortLength) {
            uint16_t shortLength;
            result = Read(shortLength);
            length = shortLength;
        } else {
            result = Read(length);
        }

        if (result == BSStorageDefs::kSuccess) {
            if (length) {
                MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
                unsigned char* text = static_cast<unsigned char*>(buffer.pPtr);
                result = Read(length, text);
                text[length] = 0;
                arString = reinterpret_cast<const char*>(text);
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return result;
    }

    __forceinline BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool aShortLength) const
    {
        BSFixedStringCS string;
        BSStorageDefs::ErrorCode result = ReadString(string, aShortLength);
        arString = BSFixedString(string);
        return result;
    }
};

class BSSystemFileStorage : public BSStorage {
public:
    bool IsGood() const;
};

namespace ModManagerPluginUtility {
void GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedString>& aPluginFiles);
}

// src: PC_PDB_2019 0x140b64670
void ModManagerPluginUtility::GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedString>& aPluginFiles)
{
    if (arManifestFile.IsGood()) {
        arManifestFile.Seek(0, BSStorageDefs::kBegin);
        BSFixedString stringHolder;
        while (arManifestFile.ReadString(stringHolder, true) == BSStorageDefs::kSuccess) {
            const char* slash = strrchr(stringHolder.QString(), '/');
            const char* dot = strrchr(stringHolder.QString(), '.');
            if (!slash)
                slash = strrchr(stringHolder.QString(), '\\');
            if (dot && *dot && slash && *slash) {
                if (!_stricmp(dot, ".esm") || !_stricmp(dot, ".esp") || !_stricmp(dot, ".esl"))
                    aPluginFiles.Add(BSFixedString(slash + 1));
            }
        }
    }
}
}   // namespace ns_ModManagerPluginUtility_GetPluginFilesFromManifest

// @f4 0x140b648d0  game/interface/menus/MainMenu_ModManager.cpp:142
namespace ns_ModManagerPluginUtility_DeleteFilesUsingManifest {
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

// src: PC_PDB_2019 0x140b648d0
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
}   // namespace ns_ModManagerPluginUtility_DeleteFilesUsingManifest

// @f4 0x140b64fa0  game/interface/menus/MainMenu_ModManager.cpp:1148
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_FinishInitModManager {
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
        virtual ~ObjectInterface();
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

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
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

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the free space read by the menu)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x430];
    unsigned int freeSpace;   // +430
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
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

    // The menu's textures, movie values, state and two login states.  src: reasoned
    extern DownloadedTextureData* ModManager_DownloadedTexturesA;
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_ModsDataMap;
    extern Scaleform::GFx::Value ModManager_BlacklistedMods;
    extern int ModManager_QueuedActions;
    extern bool ModManager_bNeedEula;
    extern bool ModManager_bLoginNeedsLink;

    // src: PC_PDB_2019 (bound names)
    void InitModsStagingFolders();
    void PopulateLibraryPluginList();
    void ShowSpinnerText(const char* text);
    void SteamAuthLoginCallback(int result);
    void DoStandardLogin(bool gotoQuickAccount);
    void FinishInitModManager();
}

// Makes the menu's textures, staging folders and data objects, fills the library, then logs in: through Steam when
// there is a Steam ticket, otherwise with the saved login, otherwise on the login screen; then shows the free space.
// src: PC_PDB_2019 0x140b64fa0
void ModManager::FinishInitModManager()
{
    ModManager_QueuedActions = 0;
    ModManager_DownloadedTexturesA = new DownloadedTextureData[125];
    InitModsStagingFolders();
    ModManager_ManagerObj.pObjectInterface->pMovieRoot->CreateObject(&ModManager_ModsDataMap, 0, 0, 0);
    ModManager_ManagerObj.pObjectInterface->pMovieRoot->CreateObject(&ModManager_BlacklistedMods, 0, 0, 0);
    PopulateLibraryPluginList();
    ModManager_bNeedEula = false;
    ModManager_bLoginNeedsLink = true;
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
        ShowSpinnerText("$Waiting for data...");
        ModManager_QueuedActions |= 2;
    } else {
        ModManager_bLoginNeedsLink = false;
        DoStandardLogin(false);
    }
    Scaleform::GFx::Value freeSpaceVal(BSGameDataSystemUtility::QInstance().freeSpace * 1024.0);
    ModManager_ManagerObj.Invoke("SetLibraryFreeSpace", 0, &freeSpaceVal, 1);
}
}   // namespace ns_ModManager_FinishInitModManager
#pragma pop_macro("SF_INLINE")

// @f4 0x140b65210  game/interface/menus/MainMenu_ModManager.cpp:1195
namespace ns_ModManager_PopulateEmail {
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

    bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* a_data, const char* a_name, const Value& a_value, bool a_isDisplayObject);
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* a_value, void* a_data);
};

class MovieRoot
{
public:
    void UIUtils_CreateManagedString(Value* a_value, const char* a_text);
};

inline Value::~Value()
{
    if (IsManaged()) {
        objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, value.data);
    }
}
} }

extern BSStringT ModManager_strDefaultEmail;
extern Scaleform::GFx::Value ModManager_LoginObj;
void ModManager_PopulateEULA(void* a_arg);
extern char str_empty[];

void ModManager_PopulateEmail(const char* apString)
{
    BSStringT text;
    text.data = 0;
    text.size = 0;
    text.capacity = 0;
    text.Set(apString, 0);

    char* old = ModManager_strDefaultEmail.data;
    ModManager_strDefaultEmail.data = text.data;
    ModManager_strDefaultEmail.size = text.size;
    ModManager_strDefaultEmail.capacity = text.capacity;
    if (old) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(old, false);
    }

    Scaleform::GFx::Value tempVal;
    UIUtils_CreateManagedString(ModManager_LoginObj.objectInterface->movieRoot, &tempVal, ModManager_strDefaultEmail.data ? ModManager_strDefaultEmail.data : str_empty);
    ModManager_LoginObj.objectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(ModManager_LoginObj.value.data, "DefaultEmail", tempVal, ModManager_LoginObj.IsDisplayObject());
    ModManager_PopulateEULA(0);
}
}   // namespace ns_ModManager_PopulateEmail

// @f4 0x140b65330  game/interface/menus/MainMenu_ModManager.cpp:1206
namespace ns_ModManager_ShowSpinnerText {
// ModManager_ShowSpinnerText: calls ShowSpinner on the interface object held in ModManager_LoginObj with the given text, when that value
// is neither undefined nor null. Scaleform::GFx::Value after CommonLibF4 (GFx_Player.h: layout, types, the inline
// constructor, destructor and Invoke); the object interface's out-of-line Invoke and ObjectRelease are placeholders;
// private stand-ins until include/ has them.

namespace Scaleform
{
    namespace GFx
    {
        // src: CommonLibF4 GFx_Player.h
        class Value
        {
        public:
            enum ValueType
            {
                kUndefined,
                kNull,
                kBoolean,
                kInt,
                kUInt,
                kNumber,
                kString,
                kStringW,
                kObject,
                kArray,
                kDisplayObject,
                kClosure,

                kManagedBit = 1 << 6,
                kConvertBit = 1 << 7,
                kTypeMask = kConvertBit | 0x0F
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);   // Invoke
                void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* object);   // ObjectRelease
            };

            Value(const char* text) : _objectInterface(0), _type(kString) { _value.string = text; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                _type = kUndefined;
            }

            int GetType() const { return _type & kTypeMask; }
            bool IsUndefined() const { return GetType() == kUndefined; }
            bool IsNull() const { return GetType() == kNull; }
            bool IsDisplayObject() const { return GetType() == kDisplayObject; }
            bool IsManagedValue() const { return (_type & kManagedBit) != 0; }
            void ReleaseManagedValue() { _objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, _value.data); }

            bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs)
            {
                return _objectInterface->Invoke(_value.data, result, name, args, numArgs, IsDisplayObject());
            }

            union ValueUnion
            {
                const char* string;
                void* data;
            };

            ObjectInterface* _objectInterface;
            int _type;
            ValueUnion _value;
        };
    }
}

extern Scaleform::GFx::Value ModManager_LoginObj;   // the interface object

void ModManager_ShowSpinnerText(const char* astrText)
{
    if (!ModManager_LoginObj.IsUndefined() && !ModManager_LoginObj.IsNull())
    {
        Scaleform::GFx::Value spinnerTextVal(astrText);
        ModManager_LoginObj.Invoke("ShowSpinner", 0, &spinnerTextVal, 1);
    }
}
}   // namespace ns_ModManager_ShowSpinnerText

// @f4 0x140b653c0  game/interface/menus/MainMenu_ModManager.cpp:1217
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DoStandardLogin {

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
namespace ModManager {
    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value ModManager_LoginObj;

    // src: PC_PDB_2019 (bound name)
    void DoStandardLogin(bool gotoQuickAccount);
}

// Tells the movie whether news is wanted by default, then shows the quick account page or the login screen.
// src: PC_PDB_2019 0x140b653c0
void ModManager::DoStandardLogin(bool gotoQuickAccount)
{
    ModManager_LoginObj.SetMember("GetNewsByDefault", Scaleform::GFx::Value(BSTSingletonSDMBase_pinstanceS_BSPlatform->GetDefaultNewsOptIn()));
    if (gotoQuickAccount) {
        ModManager_LoginObj.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        Scaleform::GFx::Value usernameVal(sBNetDeveloperUsername_uValue_str);
        ModManager_LoginObj.Invoke("ShowLoginScreen", 0, &usernameVal, 1);
    }
}
}   // namespace ns_ModManager_DoStandardLogin
#pragma pop_macro("SF_INLINE")

// @f4 0x140b65510  game/interface/menus/MainMenu_ModManager.cpp:1251
namespace ns_ModManager_AttemptLogin {
template <class T, int N, class P>
class BSStringT : public P
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
	BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
	~BSStringT()
	{
		if (pString)
			MemoryManager::Instance().Deallocate(pString, false);
	}
	BSStringT& operator=(BSStringT&& arOther)
	{
		T* pTmp = pString;
		pString = arOther.pString;
		arOther.pString = pTmp;
		unsigned short sTmp = sLen;
		sLen = arOther.sLen;
		arOther.sLen = sTmp;
		sTmp = sMaxLen;
		sMaxLen = arOther.sMaxLen;
		arOther.sMaxLen = sTmp;
		return *this;
	}
	// __declspec(noalias): Set receives the temporary string's address; the game never reloads the
	// temporary after the move into the static, so the address must not escape (noalias-on-address-taker).
	__declspec(noalias) bool Set(const T* apString, unsigned __int64 auiLength);   // 0x140044040

	T* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_LOGIN_FAILED = 0x142
	};

	class BSBethesdaPlatform
	{
	public:
		BNetResult Logout();                                                                                          // 0x142572dd0
		unsigned __int64 LoginAsync(const char* astrUsername, const char* astrPassword,
			std::function<void(BNetResult, unsigned __int64)> afCallback);                                            // 0x1425729c0
	};
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;   // BSBethesdaPlatform pInstanceS

namespace ModManager
{
	enum ASYNC_REQUEST_TYPE
	{
		ART_DEV_LOGIN = 1,
		ART_LOGIN = 4
	};

	struct AsyncModRequest;

	void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestID);
	void ShowSpinnerText(const char* astrText);                                                                  // 0x140b65330
	AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aeType, unsigned __int64 auiRequestID, const char* astrName);   // 0x140b6e9c0
	void ReturnToLoginAfterFailure(BSPlatform::BNetResult aeResult, ASYNC_REQUEST_TYPE aeType);                   // 0x140b65760
	bool ProcessAuthResult();                                                                                    // 0x140b6f2a0

	bool AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin);
}

extern BSStringT<char, -1, DynamicMemoryManagementPol> ModManager_strLastUsername;   // username
extern BSStringT<char, -1, DynamicMemoryManagementPol> ModManager_strLastPassword;   // password
extern int ModManager_AuthResult;

// src: PC_PDB_2019 0x140b65510
bool ModManager::AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin)
{
	bool bResult = false;
	if (astrUsername && *astrUsername && astrPassword && *astrPassword)
	{
		BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
		unsigned __int64 uiRequestID = BSTSingletonSDMBase_pinstanceS_BSPlatform->LoginAsync(astrUsername, astrPassword, StandardBnetCallbackFn);
		ModManager_strLastUsername = astrUsername;
		ModManager_strLastPassword = astrPassword;
		if (uiRequestID != (unsigned __int64)-1)
		{
			ShowSpinnerText("$Logging you in...");
			AddAsyncRequest(aIsDevLogin ? ART_DEV_LOGIN : ART_LOGIN, uiRequestID, 0);
			bResult = true;
		}
		else if (ModManager_AuthResult)
		{
			ProcessAuthResult();
		}
		else
		{
			ReturnToLoginAfterFailure(BSPlatform::BNET_RESULT_LOGIN_FAILED, aIsDevLogin ? ART_DEV_LOGIN : ART_LOGIN);
		}
	}
	return bResult;
}
}   // namespace ns_ModManager_AttemptLogin

// @f4 0x140b65760  game/interface/menus/MainMenu_ModManager.cpp:1288
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_ReturnToLoginAfterFailure {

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
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultNone = 0,
    };
    namespace Logger {
        // Which part of the game logs an error.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum ClientModule {
            kModuleModManager = 1,
            kModuleCreationClub = 2,
        };
    }
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        void CancelRequest(uint64_t aID);
        BNetResult Logout();
        static void LogClientErrorToBNet(Logger::ClientModule module, __int64 code, __int64 result, const char* format, ...);
        // BSPlatform::BSBethesdaPlatform::GetBNetResultString  // src: PC_PDB_2019 0x142576d70 (the shared symbol map
        // does not bind its decorated name)
        static const char* GetBNetResultString(BNetResult result);
    };
}
// The Bethesda.net service object.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequestNone = 0,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t _ID;
    };

    // The menu's movie values, state and request lists.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern int ModManager_ModDataInitState;
    extern bool ModManager_DeletingMod;
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;

    // src: PC_PDB_2019 (bound name)
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType);
}

// Logs the failed request, sends the menu back to its login screen with the error text, drops every request and
// logs out.  src: PC_PDB_2019 0x140b65760
void ModManager::ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType)
{
    const char* errorText = BSPlatform::BSBethesdaPlatform::GetBNetResultString(aResult);
    BSPlatform::BSBethesdaPlatform::LogClientErrorToBNet(BSPlatform::Logger::kModuleModManager, aType, aResult,
        "ModsMenu.AsyncRequestHandler: Did not handle: %s [ART: %u]", errorText, aType);
    ModManager_ManagerObj.Invoke("BackToLogin", 0, 0, 0);
    Scaleform::GFx::Value errorString(errorText);
    ModManager_LoginObj.Invoke("ShowLoginScreen_AfterFailure", 0, &errorString, 1);
    ModManager_ModDataInitState = 0;
    ModManager_DeletingMod = false;
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        BSTSingletonSDMBase_pinstanceS_BSPlatform->CancelRequest((*it)->_ID);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_AsyncRequestLog.clear();
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_PendingRequests.begin(), end = ModManager_PendingRequests.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_PendingRequests.clear();
    BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
}
}   // namespace ns_ModManager_ReturnToLoginAfterFailure
#pragma pop_macro("SF_INLINE")

// @f4 0x140b67650  game/interface/menus/MainMenu_ModManager.cpp:1586
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_PopulateLibraryPluginList {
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
extern Scaleform::GFx::Value ModManager_ManagerObj;
extern Scaleform::GFx::Value ModManager_LibraryPluginArray;
// The second plugin folder's name.  src: reasoned
extern const char* sModsDownloadDirectory_uValue_str;

// The menu's two folder lambdas, written as classes named after their types (lambda types cannot be named); each
// calls its out-of-line body.  src: PC_PDB_2019 (class names)
struct _lambda_9a1c741bfada78049310d1077689a9ab_ {
    bool* captured;
    VisitResult operator()(const char* path) { return MainMenu_ModManager_lambda_9a1c741b_operator_call(path); }
    // _lambda_9a1c741bfada78049310d1077689a9ab_::operator()  // src: PC_PDB_2019 0x140b6fb70
    VisitResult MainMenu_ModManager_lambda_9a1c741b_operator_call(const char* path);
};
struct _lambda_aab07fd17b7a864ed4f41b5f1033cba3_ {
    char* captured;
    VisitResult operator()(const char* path) { return MainMenu_ModManager_lambda_aab07fd1_operator_call(path); }
    // _lambda_aab07fd17b7a864ed4f41b5f1033cba3_::operator()  // src: PC_PDB_2019 0x140b70130
    VisitResult MainMenu_ModManager_lambda_aab07fd1_operator_call(const char* path);
};

namespace ModManager {
    void PopulateLibraryPluginList();
}

// Fills the library list with the plugins of the data folder and the second plugin folder, then tells the movie.
// src: PC_PDB_2019 0x140b67650
void ModManager::PopulateLibraryPluginList()
{
    ModManager_LibraryPluginArray.RemoveElements(0);
    FixedStringBuffer260 strPath;
    FormatFixedString260(&strPath, "%sdata", BSGameDataSystemUtility::QInstance().rootPath);
    // Captured by the data folder lambda.  src: reasoned
    bool getFileIndex;
    {
        _lambda_9a1c741bfada78049310d1077689a9ab_ dataVisitor = { &getFileIndex };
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
    char strcontentId[260] = {};
    const char* ccFolder = sModsDownloadDirectory_uValue_str;
    FormatFixedString260(&strPath, "%s%s", BSGameDataSystemUtility::QInstance().rootPath, ccFolder);
    {
        _lambda_aab07fd17b7a864ed4f41b5f1033cba3_ ccVisitor = { strcontentId };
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
    ModManager_ManagerObj.Invoke("onLibraryArrayChange", 0, 0, 0);
}
}   // namespace ns_ModManager_PopulateLibraryPluginList
#pragma pop_macro("SF_INLINE")

// @f4 0x140b678e0  game/interface/menus/MainMenu_ModManager.cpp:2407
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_PopulateDetailedInfo {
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

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x160 bytes)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent();
        uint64_t pad00[0x2c];
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t GetUGCAsync(const char* contentId, std::function<void (BNetResult, uint64_t, const BSUserContent&)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kGetDetails = 0x11,
    };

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

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetDetailsRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetDetailsRequest();
        BSPlatform::BSUserContent details;   // +20
    };

    // src: PC_PDB_2019 (bound names)
    void GetUGCCallbackFn(BSPlatform::BNetResult result, uint64_t handle, const BSPlatform::BSUserContent& content);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void PopulateDetailedInfo(Scaleform::GFx::Value& arModEntry);
}

// Asks Bethesda.net for the details of the mod.  src: PC_PDB_2019 0x140b678e0
void ModManager::PopulateDetailedInfo(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentIdVal;
    if (arModEntry.GetMember("contentId", &contentIdVal)) {
        const char* id = contentIdVal.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetUGCAsync(contentIdVal.GetString(), GetUGCCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new GetDetailsRequest(kGetDetails, handle, id));
        }
    }
}
}   // namespace ns_ModManager_PopulateDetailedInfo
#pragma pop_macro("SF_INLINE")

// @f4 0x140b689c0  game/interface/menus/MainMenu_ModManager.cpp:1922
namespace ns_ModManager_SubscribeToMod {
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

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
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
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void SubscribeToMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to subscribe to it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b689c0
void ModManager::SubscribeToMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value syncingVal;
    arModEntry.GetMember("contentId", &contentIdVal);
    arModEntry.GetMember("subscribeSyncing", &syncingVal);
    if (contentIdVal.IsString() && !(syncingVal.IsBool() && syncingVal.GetBool())) {
        arModEntry.SetMember("subscribeSyncing", Scaleform::GFx::Value(true));
        const char* id = contentIdVal.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->SubscribeAsync(contentIdVal.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kSubscribe, 325, id));
        }
    }
}
}   // namespace ns_ModManager_SubscribeToMod

// @f4 0x140b68be0  game/interface/menus/MainMenu_ModManager.cpp:1937
namespace ns_ModManager_UnsubscribeFromMod {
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

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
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
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void UnsubscribeFromMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to unsubscribe from it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b68be0
void ModManager::UnsubscribeFromMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value syncingVal;
    arModEntry.GetMember("contentId", &contentIdVal);
    arModEntry.GetMember("subscribeSyncing", &syncingVal);
    if (contentIdVal.IsString() && !(syncingVal.IsBool() && syncingVal.GetBool())) {
        arModEntry.SetMember("subscribeSyncing", Scaleform::GFx::Value(true));
        const char* id = contentIdVal.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->UnsubscribeAsync(contentIdVal.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kUnsubscribe, 325, id));
        }
    }
}
}   // namespace ns_ModManager_UnsubscribeFromMod

// @f4 0x140b68e00  game/interface/menus/MainMenu_ModManager.cpp:1952
namespace ns_ModManager_FollowMod {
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

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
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
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void FollowMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to follow it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b68e00
void ModManager::FollowMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value syncingVal;
    arModEntry.GetMember("contentId", &contentIdVal);
    arModEntry.GetMember("followSyncing", &syncingVal);
    if (contentIdVal.IsString() && !(syncingVal.IsBool() && syncingVal.GetBool())) {
        arModEntry.SetMember("followSyncing", Scaleform::GFx::Value(true));
        const char* id = contentIdVal.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->FollowAsync(contentIdVal.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kFollow, 325, id));
        }
    }
}
}   // namespace ns_ModManager_FollowMod

// @f4 0x140b69020  game/interface/menus/MainMenu_ModManager.cpp:1967
namespace ns_ModManager_UnfollowMod {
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

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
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
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void UnfollowMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to unfollow it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b69020
void ModManager::UnfollowMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value syncingVal;
    arModEntry.GetMember("contentId", &contentIdVal);
    arModEntry.GetMember("followSyncing", &syncingVal);
    if (contentIdVal.IsString() && !(syncingVal.IsBool() && syncingVal.GetBool())) {
        arModEntry.SetMember("followSyncing", Scaleform::GFx::Value(true));
        const char* id = contentIdVal.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->UnfollowAsync(contentIdVal.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kUnfollow, 325, id));
        }
    }
}
}   // namespace ns_ModManager_UnfollowMod

// @f4 0x140b69240  game/interface/menus/MainMenu_ModManager.cpp:1982
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_RateMod {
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

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t RateContentAsync(const char* contentId, int rating, Callback callback);
    };
}
// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRateContent = 9,
        kDownloadMod = 11,
        kRequest14 = 14,
        kCategorySearch = 15,
        kRequest16 = 16,
        kRequest17 = 17,
        kRequest22 = 22,
        kRequest24 = 24,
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
    struct GetDetailsRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // The constructor, GetDetailsRequest::GetDetailsRequest (src: PC_PDB_2019 0x140b771f0); the shared symbol
        // map does not bind its decorated name, so it is declared under the address name.
        GetDetailsRequest* ModManager_GetDetailsRequest_ctor(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~GetDetailsRequest();
        uint64_t pad20[0x2c];
    };
    struct DownloadModRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~DownloadModRequest();
        BSString path;     // +20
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

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
    void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID);
    void RateMod(Scaleform::GFx::Value& arModEntry, float aNewRating);
}

// ModManager::AddAsyncRequest (src: PC_PDB_2019 0x140b6e9c0), written out here so the compiler can inline it as the
// game's build did; marked inline so that this file defines only the function being matched.
// Makes the request object that fits the request type and adds it to the pending requests; null when Bethesda.net
// did not start the request.  src: PC_PDB_2019 0x140b6e9c0
inline ModManager::AsyncModRequest* ModManager::AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent)
{
    if (aID == (uint64_t)-1) {
        return 0;
    }
    AsyncModRequest* request;
    switch (aType) {
    case kDownloadMod:
        request = new DownloadModRequest(aType, aID, aAffectedContent);
        break;
    case kCategorySearch:
        request = new CategorySearchRequest(aType, aID, aAffectedContent);
        break;
    case kRequest16:
    case kRequest17:
        {
            void* memory = GetDetailsRequest::operator new(sizeof(GetDetailsRequest));
            request = memory ? static_cast<GetDetailsRequest*>(memory)->ModManager_GetDetailsRequest_ctor(aType, aID, aAffectedContent) : 0;
        }
        break;
    case kRequest14:
        request = new SavedGFxValueRequest(aType, aID, Scaleform::GFx::Value(aAffectedContent), 0);
        break;
    case kRequest22:
        request = new GetIntRequest(aType, aID, aAffectedContent);
        break;
    case kRequest24:
        request = new StringStringRequest(aType, aID, aAffectedContent);
        break;
    default:
        request = new AsyncModRequest(aType, aID, aAffectedContent);
        break;
    }
    AddAsyncRequest_NoCreate(request);
    return request;
}

// Sends the user's rating of a downloaded mod they did not write, rounded to a whole number, and shows it on the
// entry until Bethesda.net answers.  src: PC_PDB_2019 0x140b69240
void ModManager::RateMod(Scaleform::GFx::Value& arModEntry, float aNewRating)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value authoredVal;
    Scaleform::GFx::Value downloadedVal;
    arModEntry.GetMember("contentId", &contentIdVal);
    arModEntry.GetMember("authored", &authoredVal);
    arModEntry.GetMember("downloaded", &downloadedVal);
    if (contentIdVal.IsString() && (!authoredVal.IsBool() || !authoredVal.GetBool()) && downloadedVal.IsBool() &&
        downloadedVal.GetBool()) {
        arModEntry.SetMember("tempRating", Scaleform::GFx::Value((double)aNewRating));
        AddAsyncRequest(kRateContent,
            BSTSingletonSDMBase_pinstanceS_BSPlatform->RateContentAsync(contentIdVal.GetString(),
                (int)(float)((int)aNewRating + (aNewRating - (float)(int)aNewRating >= 0.5f ? 1 : 0)), StandardBnetCallbackFn),
            contentIdVal.GetString());
    }
}
}   // namespace ns_ModManager_RateMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b69500  game/interface/menus/MainMenu_ModManager.cpp:2061
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_ReportMod {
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

// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // Reports the mod when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned (0x30 bytes)
    class ReportMod_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        // src: PC_PDB_2019 (bound name)
        ReportMod_ConfirmCallback(Scaleform::GFx::Value& mod);
        uint8_t pad08[0x28];
    };

    // src: PC_PDB_2019 (bound name)
    void ReportMod(Scaleform::GFx::Value& arModEntry);
}

// Asks the user to confirm reporting the mod, unless a report is already being sent.  src: PC_PDB_2019 0x140b69500
void ModManager::ReportMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value syncingVal;
    arModEntry.GetMember("contentId", &contentIdVal);
    arModEntry.GetMember("reportSyncing", &syncingVal);
    if (contentIdVal.IsString() && !(syncingVal.IsBool() && syncingVal.GetBool())) {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateYesNoMessage("", "$ReportMod_Confirm", new ReportMod_ConfirmCallback(arModEntry),
                                          kWarning_ModManager, true, false);
    }
}
}   // namespace ns_ModManager_ReportMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b698d0  game/interface/menus/MainMenu_ModManager.cpp:2082
namespace ns_ModManager_StartModDownload {
struct Movie;
struct Value;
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
void ModManager_DownloadCallbackFn(BSPlatform::BNetResult, uint64_t, const char*);
struct ModService;
extern ModService* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern const char* ModManager_strCKMDownloadFolder;
uint64_t BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync(ModService*, const char*, int32_t, int32_t, const char*, uint64_t, DownloadCallback);
void ModManager_AddAsyncRequest(uint32_t, uint64_t, const char*);
void ModManager_SubscribeToMod(Value*);

void ModManager_StartModDownload(Value* arModEntry) {
    Value isSubscribedVal, isSubscribeSyncingVal, progressVal;
    arModEntry->Get("subscribed", isSubscribedVal);
    arModEntry->Get("subscribeSyncing", isSubscribeSyncingVal);
    arModEntry->Get("downloadProgress", progressVal);
    if (!(isSubscribeSyncingVal.Type() == Value::Boolean && isSubscribeSyncingVal.data.boolean) && progressVal.Type() != Value::UInt) {
        if (isSubscribedVal.Type() == Value::Boolean && isSubscribedVal.data.boolean) {
            Value contentIdVal, projectIdVal, branchIdVal, fileSizeUpperVal, fileSizeLowerVal;
            arModEntry->Get("contentId", contentIdVal);
            arModEntry->Get("projectId", projectIdVal);
            arModEntry->Get("branchId", branchIdVal);
            arModEntry->Get("fileSizeUpper", fileSizeUpperVal);
            arModEntry->Get("fileSizeLower", fileSizeLowerVal);
            uint64_t size = (static_cast<uint64_t>(fileSizeUpperVal.data.integer) << 32) | fileSizeLowerVal.data.integer;
            if (contentIdVal.Type() == Value::StringType &&
                projectIdVal.Type() == Value::Int && projectIdVal.data.signedInteger > -1 &&
                branchIdVal.Type() == Value::Int && branchIdVal.data.signedInteger > -1 && size) {
                FixedStringBuffer260 strPath;
                FormatFixedString260(&strPath, "%s%s-%d.ckm", ModManager_strCKMDownloadFolder ? ModManager_strCKMDownloadFolder : "", contentIdVal.String(), branchIdVal.data.signedInteger);
                ModManager_AddAsyncRequest(ModManager::ART_DOWNLOAD, BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, contentIdVal.String(), projectIdVal.data.signedInteger,
                    branchIdVal.data.signedInteger, strPath.Get(), size, ModManager_DownloadCallbackFn), contentIdVal.String());
            }
            fileSizeLowerVal.Clear();
            fileSizeUpperVal.Clear();
            branchIdVal.Clear();
            projectIdVal.Clear();
            contentIdVal.Clear();
        } else {
            ModManager_SubscribeToMod(arModEntry);
        }
    }
    progressVal.Clear();
    isSubscribeSyncingVal.Clear();
    isSubscribedVal.Clear();
}
}   // namespace ns_ModManager_StartModDownload

// @f4 0x140b69d40  game/interface/menus/MainMenu_ModManager.cpp:2136
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_UpdateMod {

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

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


// The plugin files of downloaded mods.  src: PC_PDB_2019 (namespace name)
namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& mod, BSFixedString& path);
    void DeleteFilesUsingManifest(const char* path);
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // src: PC_PDB_2019 (bound names)
    void SetLoadedPlugins(bool flag);
    void StartModDownload(Scaleform::GFx::Value& mod);
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod);
    void UpdateMod(Scaleform::GFx::Value& arModEntry);
}

// Deletes the mod's installed files and downloads it again; a mod that was not installed is marked to stay
// disabled after the update.  src: PC_PDB_2019 0x140b69d40
void ModManager::UpdateMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value installedVal;
    if (!arModEntry.GetMember("installed", &installedVal) || !installedVal.IsBool() || !installedVal.GetBool()) {
        arModEntry.SetMember("update_wasDisabled", Scaleform::GFx::Value(true));
    }
    BSFixedString strmanifestName;
    ModManagerPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
    ModManagerPluginUtility::DeleteFilesUsingManifest(strmanifestName.QString());
    BSSystemFile::DeleteFileA(strmanifestName.QString());
    SetLoadedPlugins(true);
    Scaleform::GFx::Value undefinedVal;
    arModEntry.SetMember("localVersion", undefinedVal);
    StartModDownload(arModEntry);
    RemoveFromNeedsUpdateCategory(arModEntry);
}
}   // namespace ns_ModManager_UpdateMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6a5e0  game/interface/menus/MainMenu_ModManager.cpp:3641
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_InstallMod_NonBNet {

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

// A plugin file.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 (bound name)
    void SetChecked(bool checked);
};

// The game's forms and plugin files.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};

// The data handler singleton.  src: PC_PDB_2019 (data name)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // src: PC_PDB_2019 (bound names)
    void SetLoadedPlugins(bool flag);
    void InstallMod_NonBNet(Scaleform::GFx::Value& arModEntry);
}

// Turns on a plugin that did not come from Bethesda.net.  src: PC_PDB_2019 0x140b6a5e0
void ModManager::InstallMod_NonBNet(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value pluginNameVal;
    arModEntry.GetMember("filename", &pluginNameVal);
    TESFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pluginNameVal.GetString());
    if (file) {
        file->SetChecked(true);
    }
    SetLoadedPlugins(true);
}
}   // namespace ns_ModManager_InstallMod_NonBNet
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6a9d0  game/interface/menus/MainMenu_ModManager.cpp:3763
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DeleteMod {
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


// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : answer(0) {}
    virtual ~IMessageBoxCallback();
    // src: reasoned
    int answer;
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // Deletes the mod when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (0x30 bytes: the answer, then the mod's movie object)
    class DeleteMod_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        DeleteMod_ConfirmCallback(Scaleform::GFx::Value& mod) : mod(mod) {}
        Scaleform::GFx::Value mod;
    };

    // src: PC_PDB_2019 (bound name)
    void DeleteMod(Scaleform::GFx::Value& arLibraryEntry);
}

// Asks the user to confirm deleting the mod.  src: PC_PDB_2019 0x140b6a9d0
void ModManager::DeleteMod(Scaleform::GFx::Value& arLibraryEntry)
{
    BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateYesNoMessage("", "$DeleteMod_Confirm", new DeleteMod_ConfirmCallback(arLibraryEntry), kWarning_ModManager, true, false);
}
}   // namespace ns_ModManager_DeleteMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6aab0  game/interface/menus/MainMenu_ModManager.cpp:3700
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DoDeleteMod {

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


// The mod manager's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void DeleteFilesUsingManifest(const char* manifestPath);
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root and two update states.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern bool ModManager_ChangedPluginOrder;
    extern bool ModManager_DeletingMod;

    // src: PC_PDB_2019 (bound names)
    void SetLoadedPlugins(bool reload);
    void FixModDependencies();
    void UninstallMod_NoUpdate(Scaleform::GFx::Value& entry);
    void UnsubscribeFromMod(Scaleform::GFx::Value& entry);
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& entry);
    void DoDeleteMod(Scaleform::GFx::Value& arModEntry);
}

// Deletes an unsubscribed mod's files and manifest, reloads the plugins and marks the entry as not downloaded; a
// subscribed mod (or one still syncing its subscription) is uninstalled and unsubscribed instead.
// src: PC_PDB_2019 0x140b6aab0
void ModManager::DoDeleteMod(Scaleform::GFx::Value& arModEntry)
{
    ModManager_DeletingMod = true;
    ModManager_ChangedPluginOrder = true;
    Scaleform::GFx::Value isSubscribedVal;
    Scaleform::GFx::Value isSubscribeSyncingVal;
    arModEntry.GetMember("subscribed", &isSubscribedVal);
    arModEntry.GetMember("subscribeSyncing", &isSubscribeSyncingVal);
    if (isSubscribedVal.IsBool() && !isSubscribedVal.GetBool() && !(isSubscribeSyncingVal.IsBool() && isSubscribeSyncingVal.GetBool())) {
        BSFixedString strmanifestName;
        ModManagerPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
        ModManagerPluginUtility::DeleteFilesUsingManifest(strmanifestName.QString());
        SetLoadedPlugins(true);
        Scaleform::GFx::Value installedVal;
        Scaleform::GFx::Value installQueuedVal;
        arModEntry.GetMember("installed", &installedVal);
        arModEntry.GetMember("installQueued", &installQueuedVal);
        BSSystemFile::DeleteFileA(strmanifestName.QString());
        FixModDependencies();
        Scaleform::GFx::Value localVersionVal;
        if (arModEntry.GetMember("localVersion", &localVersionVal) && localVersionVal.IsInt()) {
            RemoveFromNeedsUpdateCategory(arModEntry);
        }
        Scaleform::GFx::Value undefinedVal;
        arModEntry.SetMember("downloaded", Scaleform::GFx::Value(false));
        arModEntry.SetMember("installed", Scaleform::GFx::Value(false));
        arModEntry.SetMember("localVersion", undefinedVal);
        ModManager_ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
        ModManager_DeletingMod = false;
    } else {
        UninstallMod_NoUpdate(arModEntry);
        UnsubscribeFromMod(arModEntry);
    }
}
}   // namespace ns_ModManager_DoDeleteMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6ae80  game/interface/menus/MainMenu_ModManager.cpp:3787
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DeleteModFromLibrary {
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


// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : answer(0) {}
    virtual ~IMessageBoxCallback();
    // src: reasoned
    int answer;
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // Deletes the mod from the library when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (0x30 bytes: the answer, then the mod's movie object)
    class DeleteLibraryMod_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        DeleteLibraryMod_ConfirmCallback(Scaleform::GFx::Value& mod) : mod(mod) {}
        Scaleform::GFx::Value mod;
    };

    // src: PC_PDB_2019 (bound name)
    void DeleteModFromLibrary(Scaleform::GFx::Value& arLibraryEntry);
}

// Asks the user to confirm deleting the mod from the library.  src: PC_PDB_2019 0x140b6ae80
void ModManager::DeleteModFromLibrary(Scaleform::GFx::Value& arLibraryEntry)
{
    BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateYesNoMessage("", "$DeleteLibraryMod_Confirm", new DeleteLibraryMod_ConfirmCallback(arLibraryEntry), kWarning_ModManager, true, false);
}
}   // namespace ns_ModManager_DeleteModFromLibrary
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6b5c0  game/interface/menus/MainMenu_ModManager.cpp:2160
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_RemoveFromNeedsUpdateCategory {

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
extern Scaleform::GFx::Value ModManager_ModsCategoryArray;
extern Scaleform::GFx::Value ModManager_ManagerObj;

namespace ModManager {
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod);
}

// Takes the mod out of the "needs update" category's entries and tells the movie the categories changed.
// src: PC_PDB_2019 0x140b6b5c0
void ModManager::RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value entryArray;
    Scaleform::GFx::Value categoryObj;
    Scaleform::GFx::Value entryObj;
    Scaleform::GFx::Value matchContentIdObj;
    Scaleform::GFx::Value currContentIdObj;
    ModManager_ModsCategoryArray.GetElement(2, &categoryObj);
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
    Scaleform::GFx::Value categoryVal(2u);
    ModManager_ManagerObj.Invoke("onDataCategoryUpdate", 0, &categoryVal, 1);
}
}   // namespace ns_ModManager_RemoveFromNeedsUpdateCategory
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6bac0  game/interface/menus/MainMenu_ModManager.cpp:2216
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_PopulateEULA {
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

// The current time in milliseconds.  src: reasoned
extern uint64_t appTimer_uiLastTime;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kGetLegalDocuments = 21,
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

    // The menu's login movie, the legal documents and the EULA state.  src: reasoned
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern BSTArray<BSPlatform::BSLegalDocument> ModManager_LegalDocsA;
    extern float ModManager_EULATimeStamp;
    extern bool ModManager_bNeedEula;
    extern bool ModManager_bAutoAcceptEula;
    extern bool ModManager_IsDownloadingEULA;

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
// moves on to the EULA screen (or to the login when the user came from it).  src: PC_PDB_2019 0x140b6bac0
void ModManager::PopulateEULA(bool ignoreSizeZero)
{
    if (!ModManager_LegalDocsA.size && !ignoreSizeZero) {
        ShowSpinnerText("$Loading EULA...");
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetLegalDocumentsListAsync(true, GetLegalDocsCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kGetLegalDocuments, handle));
        }
        ModManager_IsDownloadingEULA = true;
        ModManager_EULATimeStamp = appTimer_uiLastTime * 0.001f;
        ModManager_bNeedEula = false;
    } else {
        ModManager_EULATimeStamp = 0.0f;
        ModManager_IsDownloadingEULA = false;
        Scaleform::GFx::Value EULAArray;
        ModManager_LoginObj.GetMember("EULAPagesA", &EULAArray);
        EULAArray.RemoveElements(0);
        for (BSTArray<BSPlatform::BSLegalDocument>::iterator it = ModManager_LegalDocsA.begin(), end = ModManager_LegalDocsA.end();
             it != end; ++it) {
            Scaleform::GFx::Value newEULAPage;
            Scaleform::GFx::Value tempVal;
            ModManager_LoginObj.pObjectInterface->pMovieRoot->CreateObject(&newEULAPage, 0, 0, 0);
            UIUtils::CreateManagedString(*ModManager_LoginObj.pObjectInterface->pMovieRoot, &tempVal, it->text ? it->text : "");
            newEULAPage.SetMember("text", tempVal);
            UIUtils::CreateManagedString(*ModManager_LoginObj.pObjectInterface->pMovieRoot, &tempVal, it->title.GetString());
            newEULAPage.SetMember("title", tempVal);
            newEULAPage.SetMember("id", Scaleform::GFx::Value(it->id));
            EULAArray.PushBack(newEULAPage);
        }
        if (ModManager_bAutoAcceptEula) {
            DoStandardLogin(true);
        } else {
            EnterEulaScreen();
        }
    }
}
}   // namespace ns_ModManager_PopulateEULA
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6bf60  game/interface/menus/MainMenu_ModManager.cpp:2273
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_AcceptLegalDocument {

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
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kAcceptLegalDocument = 0x16,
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

// Tells Bethesda.net that the user accepted a legal aiLegalDocIndex, keeping the aiLegalDocIndex's id for the answer.
// src: PC_PDB_2019 0x140b6bf60
void ModManager::AcceptLegalDocument(int aiLegalDocIndex)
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
}   // namespace ns_ModManager_AcceptLegalDocument
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6c2c0  game/interface/menus/MainMenu_ModManager.cpp:2309
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ModManager_StartCategoryRefresh {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
extern const char str_empty[];
class DynamicMemoryManagementPol {
public:
  static void Deallocate(void *block) {
    MemoryManager::Instance().Deallocate(block, false);
  }
};

template <class T, int N = -1, class Policy = DynamicMemoryManagementPol>
class BSStringT : public Policy {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  __forceinline ~BSStringT() {
    if (pString) {
      Policy::Deallocate(pString);
      pString = 0;
    }
  }
  const T *c_str() const { return pString ? pString : str_empty; }

  T *pString;
  uint16_t sLen;
  uint16_t sMaxLen;
};

typedef BSStringT<char> BSString;
template <>
class BSTArray<BSString, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                                  public BSTArrayBase {
public:
  ~BSTArray();
  BSString &operator[](unsigned i) {
    return static_cast<BSString *>(QBuffer())[i];
  }
  unsigned QSize() const { return size; }
};
namespace BSPlatform {
enum BNetResult { Success = 0 };
class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentList;
typedef std::function<void(BNetResult, unsigned __int64, const ContentList &)>
    SearchCallback;
class BSSearchParams {
public:
  int iPage, iCount, eSearchOrder;
  BSString sSearchText, sSearchAuthor;
  BSTArray<BSString, BSTArrayHeapAllocator> Categories;
  BSSearchParams() : iPage(1), iCount(500), eSearchOrder(0) {}
  void ClearCategories();
  void AddCategory(const char *);
};
class BSBethesdaPlatform {
public:
  unsigned __int64 GetSubscribedContentListAsync(SearchCallback);
  unsigned __int64 GetFollowedContentListAsync(SearchCallback);
  unsigned __int64 GetAuthoredContentListAsync(SearchCallback);
  unsigned __int64 GetFeaturedContentListAsync(SearchCallback);
  unsigned __int64 SearchContentAsync(const BSSearchParams &, SearchCallback);
  BNetResult GetCategoriesList(BSTArray<BSString, BSTArrayHeapAllocator> &,
                               bool);
};
} // namespace BSPlatform
template <class L> struct WritePolicy {
  static void Lock(L &lock) { lock.LockForWrite(); }
  static void Unlock(L &lock) { lock.UnlockWrite(); }
};
extern BSReadWriteLock ModManager_AsyncLogLock;
extern int uiDefaultNumSearchResults_uValue_str;
extern BSPlatform::BSBethesdaPlatform *BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern void *AllocateDefaultAlignedBytes(size_t);
namespace ModManager {
using namespace BSPlatform;
enum ASYNC_REQUEST_TYPE { CategorySearch = 15 };
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type, status;
  const char *userData;
};
class CategorySearchRequest : public AsyncModRequest {
public:
  CategorySearchRequest(ASYNC_REQUEST_TYPE, unsigned __int64, const char *);
  unsigned _QueriedCategory;
  ContentList _ReturnedContentList;
  static void *operator new(size_t size) {
    return AllocateDefaultAlignedBytes(size);
  }
};
void SearchContentCallbackFn(BNetResult, unsigned __int64, const ContentList &);
void AddAsyncRequest_NoCreate(AsyncModRequest *);

static __forceinline unsigned __int64
SearchContentAsync(const BSSearchParams &searchParams) {
  return BSTSingletonSDMBase_pinstanceS_BSPlatform->SearchContentAsync(searchParams,
                                           SearchContentCallbackFn);
}

// src: PC_PDB_2019 0x140b6c2c0
void StartCategoryRefresh(unsigned auiCategoryIndex) {
  BSAutoLock<BSReadWriteLock, WritePolicy> lock(ModManager_AsyncLogLock);
  BSSearchParams searchParams;
  searchParams.iPage = 1;
  searchParams.iCount = uiDefaultNumSearchResults_uValue_str > 0 ? uiDefaultNumSearchResults_uValue_str : 1;
  unsigned __int64 requestId = ~0ull;
  switch (auiCategoryIndex) {
  case 3:
    requestId =
        BSTSingletonSDMBase_pinstanceS_BSPlatform->GetSubscribedContentListAsync(SearchContentCallbackFn);
    break;
  case 4:
    requestId =
        BSTSingletonSDMBase_pinstanceS_BSPlatform->GetFollowedContentListAsync(SearchContentCallbackFn);
    break;
  case 5:
    requestId =
        BSTSingletonSDMBase_pinstanceS_BSPlatform->GetAuthoredContentListAsync(SearchContentCallbackFn);
    break;
  case 0:
    requestId =
        BSTSingletonSDMBase_pinstanceS_BSPlatform->GetFeaturedContentListAsync(SearchContentCallbackFn);
    break;
  case 1:
  case 2:
    break;

  case 6:
    searchParams.eSearchOrder = 2;
    goto search; // Join the shared search call after setting the order.
  case 7:
    searchParams.eSearchOrder = 3;
    goto search; // Join the shared search call after setting the order.
  case 8:
    searchParams.eSearchOrder = 4;
    goto search; // Join the shared search call after setting the order.
  case 9:
    searchParams.eSearchOrder = 1;
    goto search; // Join the shared search call after setting the order.
  case 10:
    searchParams.eSearchOrder = 11;
    goto search; // Join the shared search call after setting the order.
  case 11:
    searchParams.eSearchOrder = 12;
    goto search; // Join the shared search call after setting the order.
  case 12:
    searchParams.eSearchOrder = 13;
    goto search; // Join the shared search call after setting the order.
  case 13:
    searchParams.eSearchOrder = 10;
    goto search; // Join the shared search call after setting the order.
  case 14:
    searchParams.eSearchOrder = 7;
    goto search; // Join the shared search call after setting the order.
  case 15:
    searchParams.eSearchOrder = 8;
    goto search; // Join the shared search call after setting the order.
  case 16:
    searchParams.eSearchOrder = 9;
    goto search; // Join the shared search call after setting the order.
  case 17:
    searchParams.eSearchOrder = 6;
    goto search; // Join the shared search call after setting the order.
  case 18:
    searchParams.eSearchOrder = 15;
    goto search; // Join the shared search call after setting the order.
  default: {
    BSTArray<BSString, BSTArrayHeapAllocator> modCategories;
    unsigned index = auiCategoryIndex - 19;
    searchParams.eSearchOrder = 14;
    searchParams.ClearCategories();
    if (BSTSingletonSDMBase_pinstanceS_BSPlatform->GetCategoriesList(modCategories, true) == Success &&
        index < modCategories.QSize())
      searchParams.AddCategory(modCategories[index].c_str());
  }
  search:
    requestId = SearchContentAsync(searchParams);
  }
  if (requestId != ~0ull) {
    CategorySearchRequest *request =
        new CategorySearchRequest(CategorySearch, requestId, 0);
    AddAsyncRequest_NoCreate(request);
    if (request)
      request->_QueriedCategory = auiCategoryIndex;
  }
}
} // namespace ModManager
}   // namespace ns_ModManager_StartCategoryRefresh
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b6c6c0  game/interface/menus/MainMenu_ModManager.cpp:1522
namespace ns_ModManager_RefreshDownloadedModsInfo {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

extern const char str_empty[1];

template <class T, unsigned int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const T* c_str() const { return pString ? pString : str_empty; }

    T acBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(BSStringT<char, 260, FixedLengthMemoryManagementPol>* apString, const char* apFormat, ...);
int BSsprintf_char_uint64(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance();

    char pad[0x44c];
    char acDataPath[0x104];
};

namespace BSSystemFile
{
    enum ErrorCode { kErrorNone = 0 };
}

class BSSystemFile_DeleteFileA_
{
public:
    static BSSystemFile::ErrorCode BSSystemFile_DeleteFileA(const char* apPath);
};

struct _WIN32_FIND_DATAA
{
    uint32_t dwFileAttributes;
    char pad04[0x28];
    char cFileName[260];
    char pad130[0x140 - 0x130];
};

class BSSystemDir
{
public:
    BSSystemDir(const char* apPath) { BSSystemDir_ctor(apPath); }
    ~BSSystemDir();
    void BSSystemDir_ctor(const char* apPath);
    BSSystemFile::ErrorCode NextEntry(bool& abIsComplete);

    char pad000[0x110];
    _WIN32_FIND_DATAA kFindData;
    char pad250[0x254 - 0x250];
    BSSystemFile::ErrorCode eLastError;
    char pad258[0x260 - 0x258];
};

enum BSContainer_ForEachResult
{
    kStop = 0,
    kContinue = 1
};

template <class F>
__forceinline void ForEachFileInDir(const char* apPath, F&& arFunctor)
{
    BSContainer_ForEachResult eresult = kContinue;
    BSSystemDir dir(apPath);
    if (dir.eLastError == BSSystemFile::kErrorNone)
    {
        bool bisComplete = false;
        while (eresult == kContinue && !bisComplete && dir.eLastError == BSSystemFile::kErrorNone)
        {
            if (dir.NextEntry(bisComplete) == BSSystemFile::kErrorNone && !bisComplete && (dir.kFindData.dwFileAttributes & 0x2a0))
            {
                char acfullPath[260];
                BSsprintf_char_uint64(acfullPath, 0x104, "%s/%s", apPath, dir.kFindData.cFileName);
                eresult = arFunctor(acfullPath);
            }
        }
    }
}

struct ModInfoCollector
{
    BSContainer_ForEachResult MainMenu_ModManager_lambda_a4f87ba9_operator_call(const char* apPath);
    BSContainer_ForEachResult operator()(const char* apPath) { return MainMenu_ModManager_lambda_a4f87ba9_operator_call(apPath); }

    ModInfoCollector(char* apstrTemp, bool* apwaitingOnInfo) : pstrTemp(apstrTemp), pwaitingOnInfo(apwaitingOnInfo) {}

    char* pstrTemp;
    bool* pwaitingOnInfo;
};

struct StaleModFileRemover
{
    BSContainer_ForEachResult operator()(const char* apPath)
    {
        const char* pext = strrchr(apPath, '.');
        if (pext && !_stricmp(pext, ".ckm"))
            BSSystemFile_DeleteFileA_::BSSystemFile_DeleteFileA(apPath);
        return kContinue;
    }

    bool bunused;
};

extern const char* sModsDownloadDirectory_uValue_str;
extern const char str_s_s[5];
extern const char* ModManager_strCKMDownloadFolder;
extern Scaleform::GFx::Value ModManager_ModsCategoryArray;

namespace ModManager
{
// src: PC_PDB_2019 0x140b6c6c0
void RefreshDownloadedModsInfo()
{
    bool waitingOnInfo = false;
    char strTemp[260];
    memset(strTemp, 0, sizeof(strTemp));
    BSStringT<char, 260, FixedLengthMemoryManagementPol> strPath;
    const char* pmodsFolder = sModsDownloadDirectory_uValue_str;
    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&strPath, str_s_s, BSGameDataSystemUtility::QInstance().acDataPath, pmodsFolder);

    ForEachFileInDir(strPath.c_str(), ModInfoCollector(strTemp, &waitingOnInfo));
    StaleModFileRemover kRemover;
    StaleModFileRemover* apRemover[1] = { &kRemover };
    *apRemover[0] = StaleModFileRemover();
    ForEachFileInDir(ModManager_strCKMDownloadFolder ? ModManager_strCKMDownloadFolder : str_empty, StaleModFileRemover());

    if (!waitingOnInfo)
    {
        Scaleform::GFx::Value entryArray;
        Scaleform::GFx::Value categoryObj;
        ModManager_ModsCategoryArray.GetElement(2, &categoryObj);
        categoryObj.SetMember("loaded", Scaleform::GFx::Value(true));
        categoryObj.SetUndefined();
    }
}
}
}   // namespace ns_ModManager_RefreshDownloadedModsInfo

// @f4 0x140b6d030  game/interface/menus/MainMenu_ModManager.cpp:1782
namespace ns_ModManager_IsModBlacklisted {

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

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The content ids of the mods that may not be installed.  src: reasoned
    extern BSTArray<BSString> ModManager_BlacklistedModsA;

    // src: PC_PDB_2019 (bound name)
    bool IsModBlacklisted(const char* strContentId);
}

// Whether the mod's content id is on the blacklist.  src: PC_PDB_2019 0x140b6d030
bool ModManager::IsModBlacklisted(const char* strContentId)
{
    bool found = false;
    for (BSTArray<BSString>::iterator it = ModManager_BlacklistedModsA.begin(), end = ModManager_BlacklistedModsA.end(); it != end; ++it) {
        found = strcmp((*it).c_str(), strContentId) == 0;
        if (found) {
            break;
        }
    }
    return found;
}
}   // namespace ns_ModManager_IsModBlacklisted

// @f4 0x140b6d0c0  game/interface/menus/MainMenu_ModManager.cpp:2436
namespace ns_ModManager_LoadThumbnail {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const throw();
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject) throw();
        void ObjectRelease(Value* value, void* data) throw();
    };

    Value() throw() : interface(0), type(0) {}
    explicit Value(uint32_t number) throw() : interface(0), type(4) { data.uintValue = number; }

    ~Value() throw()
    {
        if (IsManaged()) {
            interface->ObjectRelease(this, data.object);
            interface = 0;
        }
        type = 0;
    }

    bool IsManaged() const throw() { return (type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (type & 0x8f) == 10; }
    const char* GetString() const throw() { return IsManaged() ? *data.managedString : data.string; }
    uint32_t GetUInt() const throw() { return data.uintValue; }

    bool GetMember(const char* name, Value* value) const throw()
    {
        return interface->GetMember(data.object, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) throw()
    {
        return interface->SetMember(data.object, name, value, IsDisplayObject());
    }

private:
    ObjectInterface* interface;
    uint32_t type;
    union {
        void* object;
        const char* string;
        const char** managedString;
        uint32_t uintValue;
    } data;
    uint64_t dataAux;
};
}
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_NONE = 0x145,
    };
}

// Engine string: heap buffer plus length and capacity.  src: PDB 1.10.155
struct BSStringT
{
    BSStringT() throw() : string(0), length(0), capacity(0) {}

    char* string;       // 0x00
    uint16_t length;    // 0x08
    uint16_t capacity;  // 0x0a
};

void* AllocateDefaultAlignedBytes(size_t size) throw();

namespace ModManager
{
    enum ASYNC_REQUEST_TYPE
    {
        ART_DOWNLOAD_IMAGE = 0x13,
    };

    // src: PDB 1.10.155 (CreationClub::AsyncModRequest layout)
    class AsyncModRequest
    {
    public:
        AsyncModRequest(ASYNC_REQUEST_TYPE type, const char* affectedContentID) throw()
            : id(0), type(type), result(BSPlatform::BNET_NONE), affectedContentID(affectedContentID) {}
        virtual ~AsyncModRequest() throw();

        uint64_t id;                        // 0x08
        ASYNC_REQUEST_TYPE type;            // 0x10
        BSPlatform::BNetResult result;      // 0x14
        const char* affectedContentID;      // 0x18
    };

    class DownloadImageRequest : public AsyncModRequest
    {
    public:
        static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block) throw();

        explicit DownloadImageRequest(const char* contentID) throw()
            : AsyncModRequest(ART_DOWNLOAD_IMAGE, contentID), buffer(0), size(0), reserved(0) {}
        virtual ~DownloadImageRequest() throw();

        BSStringT textureName;      // 0x20
        void* buffer;               // 0x30
        uint32_t size;              // 0x38
        uint32_t reserved;          // 0x3c
    };
}

struct ThumbnailImage
{
    char pad00[0x18];
    uint32_t loadState;     // 0x18
    uint32_t refCount;      // 0x1c
};

typedef std::function<void (BSPlatform::BNetResult, uint64_t)> BNetRequestCallback;

extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;

ThumbnailImage* ModManager_GetDownloadedTexture(const char* textureName) throw();
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* string, const char* text, uint32_t length) throw();
void* operator_new_array(uint32_t size) throw();
void ModManager_StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t id);
uint64_t BSPlatform_BSBethesdaPlatform_DownloadImageAsync(void* platform, const char* url, void* buffer, uint32_t size, BNetRequestCallback callback) throw();
void ModManager_AddAsyncRequest_NoCreate(ModManager::DownloadImageRequest* request) throw();

void ModManager_LoadThumbnail(Scaleform::GFx::Value& arDataObj)
{
    Scaleform::GFx::Value contentIdVal;
    Scaleform::GFx::Value imageNameVal;
    Scaleform::GFx::Value thumbnailURLVal;
    Scaleform::GFx::Value thumbnailSizeVal;
    if (arDataObj.GetMember("contentId", &contentIdVal) && arDataObj.GetMember("thumbnailURL", &thumbnailURLVal)
        && arDataObj.GetMember("thumbnailSize", &thumbnailSizeVal))
    {
        ThumbnailImage* image;
        if (arDataObj.GetMember("imageTextureName", &imageNameVal)
            && (image = ModManager_GetDownloadedTexture(imageNameVal.GetString())) != 0)
        {
            ++image->refCount;
            image->loadState = 1;
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2));
        }
        else
        {
            ModManager::DownloadImageRequest* request = new ModManager::DownloadImageRequest(contentIdVal.GetString());
            BSStringT_char_1_DynamicMemoryManagementPol_Set(&request->textureName, imageNameVal.GetString(), 0);
            request->size = thumbnailSizeVal.GetUInt();
            request->buffer = operator_new_array(thumbnailSizeVal.GetUInt());
            request->id = BSPlatform_BSBethesdaPlatform_DownloadImageAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, thumbnailURLVal.GetString(), request->buffer, thumbnailSizeVal.GetUInt(),
                                        BNetRequestCallback(ModManager_StandardBnetCallbackFn));
            ModManager_AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1));
        }
    }
}
}   // namespace ns_ModManager_LoadThumbnail

// @f4 0x140b6d420  game/interface/menus/MainMenu_ModManager.cpp:2477
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_LoadDetailedImage {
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
    unsigned int GetUInt() const { return mValue.UIValue; }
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

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kDownloadDetailedImage = 20,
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
    void LoadDetailedImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId);
}

// Shows one of a mod's detail images: reuses the texture when it is already downloaded, otherwise starts the
// download.  src: PC_PDB_2019 0x140b6d420
void ModManager::LoadDetailedImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId)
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
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2u));
        } else {
            DownloadImageRequest* request = new DownloadImageRequest(kDownloadDetailedImage, astrContentId);
            request->textureName.Set(imageNameVal.GetString(), 0);
            request->size = imageSizeVal.GetUInt();
            request->buffer = new unsigned char[imageSizeVal.GetUInt()];
            request->_ID = BSTSingletonSDMBase_pinstanceS_BSPlatform->DownloadImageAsync(imageURLVal.GetString(), request->buffer, request->size,
                StandardBnetCallbackFn);
            AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1u));
        }
    }
}
}   // namespace ns_ModManager_LoadDetailedImage
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6d750  game/interface/menus/MainMenu_ModManager.cpp:4111
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_UnregisterImage {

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
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoadThumbnail = 0x13,
        kLoadImage = 0x14,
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
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound names)
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void UnregisterImage(Scaleform::GFx::Value& arDataObj);
}

// Drops one use of an image's texture, and cancels the download of that image if one is waiting.
// src: PC_PDB_2019 0x140b6d750
void ModManager::UnregisterImage(Scaleform::GFx::Value& arDataObj)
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
        ModManager_AsyncLogLock.LockForWrite();
        bool found = false;
        for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(); !found && it != ModManager_AsyncRequestLog.end(); ++it) {
            if ((*it)->type == kLoadThumbnail || (*it)->type == kLoadImage) {
                if (!_stricmp((*it)->contentId, imageNameVal.GetString())) {
                    BSTSingletonSDMBase_pinstanceS_BSPlatform->CancelRequest((*it)->handle);
                    found = true;
                    static_cast<ImageRequest*>(*it)->state = 4;
                }
            }
        }
        ModManager_AsyncLogLock.UnlockWrite();
    }
}
}   // namespace ns_ModManager_UnregisterImage
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6ddf0  game/interface/menus/MainMenu_ModManager.cpp:4292
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_CloseModManager {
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

    void SetNull() { ChangeType(VT_Null); }
    void ChangeType(ValueType type)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = type;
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
// The Bethesda.net service object.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The input map singleton.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateOKMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type, bool flag);
};
// The message box singleton.  src: PC_PDB_2019 (MessageMenuManager* pinstanceS)
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// How many frames a released image waits before it is freed.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> uNumFramesBeforeImageRelease;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t _ID;
    };

    // Resets the game after the mods changed, once the user confirms.  src: PC_PDB_2019 (class name); layout src:
    // reasoned (0x10 bytes)
    class ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        ModsChanged_ConfirmResetCallback() : answer(0) {}
        int answer;
    };

    // The menu's locks, request lists, movie values and state.  src: reasoned
    extern BSReadWriteLock ModManager_AsyncLogLock;
    extern BSReadWriteLock ModManager_LoadImageLock;
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;
    extern BSTArray<void*> ModManager_PendingImageLoads;
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern Scaleform::GFx::Value ModManager_LibraryPluginArray;
    extern Scaleform::GFx::Value ModManager_ModsCategoryArray;
    extern Scaleform::GFx::Value ModManager_ModsDataMap;
    extern Scaleform::GFx::Value ModManager_BlacklistedMods;
    extern int ModManager_ModDataInitState;
    extern unsigned int ModManager_NumFramesBeforeImageRelease;
    extern unsigned int ModManager_QueuedActions;
    extern bool ModManager_ChangedPluginOrder;

    // src: PC_PDB_2019 (bound name)
    void CloseModManager();
}

// Cancels and frees every request, drops the menu's movie values and, when the plugins changed, asks the user to
// reset the game.  src: PC_PDB_2019 0x140b6ddf0
void ModManager::CloseModManager()
{
    ModManager_AsyncLogLock.LockForWrite();
    ModManager_LoadImageLock.LockForWrite();
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        BSTSingletonSDMBase_pinstanceS_BSPlatform->CancelRequest((*it)->_ID);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_AsyncRequestLog.clear();
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_PendingRequests.begin(), end = ModManager_PendingRequests.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_PendingRequests.clear();
    ModManager_PendingImageLoads.clear();
    ModManager_LoadImageLock.UnlockWrite();
    ModManager_AsyncLogLock.UnlockWrite();
    ModManager_LibraryPluginArray.SetNull();
    ModManager_ManagerObj.SetNull();
    ModManager_LoginObj.SetNull();
    ModManager_ModsCategoryArray.SetNull();
    ModManager_ModsDataMap.SetNull();
    ModManager_BlacklistedMods.SetNull();
    BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(false);
    ModManager_ModDataInitState = 0;
    ModManager_NumFramesBeforeImageRelease = uNumFramesBeforeImageRelease.uValue.u;
    ModManager_QueuedActions |= 0x10;
    if (ModManager_ChangedPluginOrder) {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage("", "$ChangedMods_ConfirmReset", new ModsChanged_ConfirmResetCallback(),
                                       kWarning_ModManager, false);
        ModManager_ChangedPluginOrder = false;
    }
    ModManager_QueuedActions &= ~4u;
}
}   // namespace ns_ModManager_CloseModManager
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6e220  game/interface/menus/MainMenu_ModManager.cpp:3986
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DisableAllMods {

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

// A plugin file.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 (bound name)
    void SetChecked(bool checked);
};
// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root and its library list.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LibraryPluginArray;

    // src: PC_PDB_2019 (bound names)
    void UninstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry);
    void SetLoadedPlugins(bool refresh);
    void DisableAllMods();
}

// Uninstalls every mod of the library list and unchecks every plain plugin.  src: PC_PDB_2019 0x140b6e220
void ModManager::DisableAllMods()
{
    Scaleform::GFx::Value pluginDataEntry;
    unsigned int count = ModManager_LibraryPluginArray.IsArray() ? ModManager_LibraryPluginArray.GetArraySize() : 0;
    for (unsigned int i = 0; i < count; ++i) {
        Scaleform::GFx::Value dataObjVal;
        ModManager_LibraryPluginArray.GetElement(i, &pluginDataEntry);
        pluginDataEntry.GetMember("dataObj", &dataObjVal);
        if (dataObjVal.IsObject()) {
            UninstallMod_NoUpdate(dataObjVal);
            ModManager_ManagerObj.Invoke("onDataObjectChange", 0, &dataObjVal, 1);
        } else {
            Scaleform::GFx::Value filename;
            pluginDataEntry.GetMember("filename", &filename);
            TESFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(filename.GetString());
            if (file) {
                file->SetChecked(false);
            }
            SetLoadedPlugins(true);
        }
    }
    SetLoadedPlugins(true);
}
}   // namespace ns_ModManager_DisableAllMods
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6ec20  game/interface/menus/MainMenu_ModManager.cpp:795
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_WaitingOnAsyncTask {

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
namespace ModManager {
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
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    bool WaitingOnAsyncTask(ASYNC_REQUEST_TYPE aType);
}

// Whether a request of the given type is pending or queued.  src: PC_PDB_2019 0x140b6ec20
bool ModManager::WaitingOnAsyncTask(ASYNC_REQUEST_TYPE aType)
{
    ModManager_AsyncLogLock.LockForRead();
    bool found = false;
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(); !found && it != ModManager_AsyncRequestLog.end(); ++it) {
        found = *it && (*it)->type == aType;
    }
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_PendingRequests.begin(); !found && it != ModManager_PendingRequests.end(); ++it) {
        found = *it && (*it)->type == aType;
    }
    ModManager_AsyncLogLock.UnlockRead();
    return found;
}
}   // namespace ns_ModManager_WaitingOnAsyncTask
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6edc0  game/interface/menus/MainMenu_ModManager.cpp:833
namespace ns_ModManager_DownloadCallbackFn {
// A string owned by the dictionary entry (only its address is passed on here).
struct BSStringT {
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// One entry of the global name dictionary.  src: ModManager_DownloadCallbackFn
struct DictionaryEntry {
    uint64_t unk00;
    uint64_t key;    // +0x08, the value searched for
    uint32_t unk10;
    int32_t value;   // +0x14, written from the first argument
    uint64_t unk18;
    BSStringT text;  // +0x20, written from the third argument
};


extern DictionaryEntry** ModManager_AsyncRequestLog;  // entry table
extern uint32_t ModManager_AsyncRequestLog_iSize;           // entry count
extern BSReadWriteLock ModManager_AsyncLogLock;    // guards the table

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // lock_read
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // unlock_read
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* text, const char* source, uint32_t length);  // Set

// Holds the read lock for the duration of the lookup.
struct ReadLockScope {
    BSReadWriteLock* lock;

    explicit ReadLockScope(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
    ~ReadLockScope() { BSReadWriteLock_UnlockRead(lock); }
};

// src: ModManager_DownloadCallbackFn
void ModManager_DownloadCallbackFn(int32_t aeResult, uint64_t aRequestID, const char* apModFile) {
    ReadLockScope lock(&ModManager_AsyncLogLock);

    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog_iSize && index == 0xFFFFFFFF; ++i) {
        if (ModManager_AsyncRequestLog[i]->key == aRequestID)
            index = i;
    }

    if (index != 0xFFFFFFFF) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&ModManager_AsyncRequestLog[index]->text, apModFile, 0);
        ModManager_AsyncRequestLog[index]->value = aeResult;
    }
}
}   // namespace ns_ModManager_DownloadCallbackFn

// @f4 0x140b6f080  game/interface/menus/MainMenu_ModManager.cpp:882
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ModManager_GetBlacklistCallbackFn {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
enum BNetResult : int;
}
extern const char str_empty[];
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short usLen, usMaxLen;
  const Char *c_str() const { return pString ? pString : str_empty; }
  bool Set(const Char *, size_t);
  BSStringT(const BSStringT &rhs) : pString(0), usLen(0), usMaxLen(0) {
    Set(rhs.c_str(), 0);
  }
  int StrCmp(const BSStringT &other) const {
    const Char *rhs = other.c_str();
    const Char *lhs = c_str();
    int result = 0;
    if (rhs)
      result = _stricmp(lhs, rhs);
    else if (pString)
      result = 1;
    return result;
  }
  bool operator==(const BSStringT &other) const { return !StrCmp(other); }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(data); }
  struct const_iterator {
    const T *current;
    const_iterator(const T *it) : current(it) {}
    const T &operator*() const { return *current; }
    bool operator!=(const const_iterator &rhs) const {
      return current != rhs.current;
    }
    const_iterator &operator++() {
      ++current;
      return *this;
    }
  };
  const_iterator begin() const { return size == 0 ? 0 : entries(); }
  const_iterator end() const { return size == 0 ? 0 : entries() + size; }
  void push_back(const T &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<Allocator> functor(this);
      index = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (entries() + index) T(value);
  }
};
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type;
  BSPlatform::BNetResult result;
};
extern BSReadWriteLock ModManager_AsyncLogLock;
extern BSTArray<AsyncModRequest *> ModManager_AsyncRequestLog;
extern BSTArray<BSString> ModManager_BlacklistedModsA;
namespace ModManager {
// src: PC_PDB_2019 0x140b6f080
void GetBlacklistCallbackFn(BSPlatform::BNetResult aeResult,
                            unsigned __int64 aRequestID,
                            const BSTArray<BSString> &arBlacklist) {
  ModManager_AsyncLogLock.LockForRead();
  const unsigned __int64 id = aRequestID;
  unsigned request = ~0u;
  for (unsigned i = 0, count = ModManager_AsyncRequestLog.size; i < count && request == ~0u;
       ++i)
    if (ModManager_AsyncRequestLog.entries()[i]->requestId == id)
      request = i;
  if (request != ~0u) {
    for (const BSString &item : arBlacklist) {
      unsigned found = ~0u;
      for (unsigned i = 0, count = ModManager_BlacklistedModsA.size;
           i < count && found == ~0u; ++i)
        if (ModManager_BlacklistedModsA.entries()[i] == item)
          found = i;
      if (found == ~0u)
        ModManager_BlacklistedModsA.push_back(item);
    }
    ModManager_AsyncRequestLog.entries()[request]->result = aeResult;
  }
  ModManager_AsyncLogLock.UnlockRead();
}
} // namespace ModManager
}   // namespace ns_ModManager_GetBlacklistCallbackFn
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b6f2a0  game/interface/menus/MainMenu_ModManager.cpp:913
namespace ns_ModManager_ProcessAuthResult {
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

// The login movie object.  src: reasoned
extern Scaleform::GFx::Value ModManager_LoginObj;
// The result of the last sign-in (0 when it worked).  src: reasoned
extern int32_t ModManager_AuthResult;

namespace ModManager {
// ModManager::ProcessAuthResult  // src: modding community (Buffout 4 PDB)
bool ProcessAuthResult();

// After a failed sign-in, shows the login screen again with the error; true when the sign-in worked.
bool ProcessAuthResult()
{
    Scaleform::GFx::Value errorString("BNET_UNKNOWN_ERROR");
    if (ModManager_AuthResult != 0) {
        ModManager_LoginObj.Invoke("ShowLoginScreen_AfterFailure", 0, &errorString, 1);
    }
    return ModManager_AuthResult == 0;
}
}
}   // namespace ns_ModManager_ProcessAuthResult

// @f4 0x140b6f350  game/interface/menus/MainMenu_ModManager.cpp:979
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_SteamAuthLoginCallback {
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
namespace ModManager {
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
// src: PC_PDB_2019 0x140b6f350
void ModManager::SteamAuthLoginCallback(int result)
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
}   // namespace ns_ModManager_SteamAuthLoginCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6f470  game/interface/menus/MainMenu_ModManager.cpp:1002
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_SteamAuthLinkCallback {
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
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLinkSteam = 3,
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
    extern bool ModManager_bLoginNeedsLink;
    extern Scaleform::GFx::Value ModManager_LoginObj;

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void SteamAuthLinkCallback(int result);
}

// Links the Bethesda.net account to Steam with the user's Steam ticket; with no ticket, shows the login screen with
// an error.  src: PC_PDB_2019 0x140b6f470
void ModManager::SteamAuthLinkCallback(int result)
{
    unsigned char* strAuthID;
    uint64_t AuthIDSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(strAuthID, AuthIDSize);
    if (strAuthID && *strAuthID) {
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->LinkSteamAsync(strAuthID, AuthIDSize, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kLinkSteam, handle));
        }
    } else if (ModManager_bLoginNeedsLink) {
        Scaleform::GFx::Value args[2];
        args[1] = "FAILED_TO_LINK_TO_STEAM";
        ModManager_LoginObj.Invoke("ShowLoginScreen", 0, args, 2);
    }
}
}   // namespace ns_ModManager_SteamAuthLinkCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x140b73eb0  game/interface/menus/MainMenu_ModManager.cpp:3499
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_HandleQueuedActions {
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

// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return data ? data : ""; }
    C* data;
    uint16_t size;
    uint16_t capacity;
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kFinishInit = 0,
        kPopulateData = 1,
        kClose = 2,
        kTextEntered = 3,
        kCleanup = 4,
    };

    // The queued actions, the menu's movie roots, the text the user typed and two menu states.  src: reasoned
    extern uint32_t ModManager_QueuedActions;
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern BSStringT<char, -1, DynamicMemoryManagementPol> ModManager_strEnteredText;
    extern bool ModManager_DeletingMod;

    // src: PC_PDB_2019 (bound names)
    void FinishInitModManager();
    bool AttemptToCloseManager(Scaleform::GFx::Value& menuObject);
    void PopulateModData();
    void HandleQueuedActions(Scaleform::GFx::Value arMenuObj);
}

// The game's data handler, whether the game waits for its data, and whether the data is loaded.  src: reasoned
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool bTESTGameDataWait_uValue_str;
extern bool Main_bGameDataLoaded;

// Runs the actions queued for the menu: finishing its start, closing it, filling it with data, and passing on the
// text typed on the virtual keyboard.  src: PC_PDB_2019 0x140b73eb0
void ModManager::HandleQueuedActions(Scaleform::GFx::Value arMenuObj)
{
    if ((((ModManager_QueuedActions >> kFinishInit) & 1) ? true : false) && !(((ModManager_QueuedActions >> kCleanup) & 1) ? true : false) &&
        BSTSingletonSDMBase_pinstanceS_TESDataHandler && (!bTESTGameDataWait_uValue_str || Main_bGameDataLoaded)) {
        FinishInitModManager();
    }
    if ((((ModManager_QueuedActions >> kClose) & 1) ? true : false) && Main_bGameDataLoaded && !ModManager_DeletingMod) {
        AttemptToCloseManager(arMenuObj);
    }
    if (((ModManager_QueuedActions >> kPopulateData) & 1) ? true : false) {
        PopulateModData();
    }
    if (((ModManager_QueuedActions >> kTextEntered) & 1) ? true : false) {
        Scaleform::GFx::Value enteredTextVal(ModManager_strEnteredText.c_str());
        ModManager_ManagerObj.Invoke("onVKBTextEntered", 0, &enteredTextVal, 1);
        ModManager_LoginObj.Invoke("onVKBTextEntered", 0, &enteredTextVal, 1);
        ModManager_QueuedActions &= ~(1u << kTextEntered);
    }
}
}   // namespace ns_ModManager_HandleQueuedActions
#pragma pop_macro("SF_INLINE")

// @f4 0x140b745b0  game/interface/menus/MainMenu_ModManager.cpp:3908
namespace ns_ModManager_DoDeleteAllMods {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  struct iterator {
    T *value;
    iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const iterator &other) const {
      return value != other.value;
    }
    iterator &operator++() {
      ++value;
      return *this;
    }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

namespace Scaleform {
namespace GFx {

class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);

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
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int IValue;
    uint32_t UValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(double value) : pObjectInterface(0), Type(VT_Number) {
    mValue.NValue = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }

  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetMember(const char *name, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;
extern BSReadWriteLock ModManager_AsyncLogLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
extern void *BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern void BSPlatform_BSBethesdaPlatform_CancelRequest(void *, unsigned __int64);
extern bool BSPlatform_BSBethesdaPlatform_DeleteRequest(void *, unsigned __int64);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, Value *, const char *, const Value *,
                          size_t, bool);
extern unsigned Scaleform_GFx_Value_ObjectInterface_GetArraySize(void *, void *);
extern bool Scaleform_GFx_Value_ObjectInterface_GetElement(void *, void *, unsigned, Value *);
extern Value ModManager_ModsDataMap, ModManager_ManagerObj, ModManager_LibraryPluginArray;
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type, category;
  const char *userData;
};
extern BSTArray<AsyncModRequest *> ModManager_AsyncRequestLog;
extern void ModManager_DoDeleteModFromLibrary(Value &);
namespace ModManager {
// src: PC_PDB_2019 0x140b745b0
void DoDeleteAllMods() {
  BSReadWriteLock_LockForWrite(&ModManager_AsyncLogLock);
  for (auto it = ModManager_AsyncRequestLog.begin(); it != ModManager_AsyncRequestLog.end();) {
    AsyncModRequest *req = *it;
    if (req->type == 11) {
      BSPlatform_BSBethesdaPlatform_CancelRequest(BSTSingletonSDMBase_pinstanceS_BSPlatform, req->requestId);
      Value dataObj;
      ModManager_ModsDataMap.GetMember(req->userData, &dataObj);
      if ((dataObj.Type & Value::VTC_TypeMask) != Value::VT_Undefined) {
        dataObj.SetMember("downloadProgress", Value(-1.0));
        Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj.pObjectInterface,
                      ModManager_ManagerObj.mValue.pData, 0, "onDataObjectChange",
                      &dataObj, 1, ModManager_ManagerObj.IsDisplayObject());
      }
      it = ModManager_AsyncRequestLog.erase(it.value);
      BSPlatform_BSBethesdaPlatform_DeleteRequest(BSTSingletonSDMBase_pinstanceS_BSPlatform, req->requestId);
    } else
      ++it;
  }
  BSReadWriteLock_UnlockWrite(&ModManager_AsyncLogLock);
  Value currLibraryEntry;
  unsigned size = (ModManager_LibraryPluginArray.Type & Value::VTC_TypeMask) == 9
                      ? Scaleform_GFx_Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.pObjectInterface,
                                      ModManager_LibraryPluginArray.mValue.pData)
                      : 0;
  for (unsigned i = 0; i < size;) {
    Scaleform_GFx_Value_ObjectInterface_GetElement(ModManager_LibraryPluginArray.pObjectInterface, ModManager_LibraryPluginArray.mValue.pData, i,
                  &currLibraryEntry);
    ModManager_DoDeleteModFromLibrary(currLibraryEntry);
    unsigned next = Scaleform_GFx_Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.pObjectInterface,
                                  ModManager_LibraryPluginArray.mValue.pData);
    if (next == size)
      ++i;
    size = next;
  }
}
} // namespace ModManager
}   // namespace ns_ModManager_DoDeleteAllMods

// @f4 0x140b753a0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ReleaseNote {
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *self, char const *apString, unsigned __int64 auiMaxLen);
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  BSStringT(const BSStringT &s) : pString(0), sLen(0), sMaxLen(0) {
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this, s.pString ? s.pString : "", 0);
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
  template <class P>
  void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);

};
namespace BSPlatform {
class BSUserContent {
public:
    class ReleaseNote {
        BSString first, second, third, fourth, fifth;
        unsigned version;
    };
};
}
typedef BSPlatform::BSUserContent::ReleaseNote Note;
template<> template<>
// src: PC_PDB_2019 0x140b753a0
void BSTArray<Note>::ConstructItems<const Note&>(unsigned aiStartIndex, unsigned aiCount, const Note& aP0) {
    Note* next = static_cast<Note*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Note(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ReleaseNote

// @f4 0x140b755a0  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSPlatform_BSUserContent {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
    class BSUserContent
    {
    public:
        BSUserContent& operator=(const BSUserContent& other);

    private:
        unsigned char opaqueState[0x158];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const;

    bool empty() const { return size == 0; }
    const T* begin() const { return empty() ? 0 : static_cast<const T*>(data); }
    const T* end() const { return empty() ? 0 : static_cast<const T*>(data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    bool Reserve(uint32_t newCapacity)
    {
        if (capacity < newCapacity)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            return SetAllocSize(functor, capacity, newCapacity, sizeof(T));
        }
        return true;
    }

    void Append(const T& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = AddUninitialized(functor, capacity, sizeof(T));
        }
        if (index != static_cast<uint32_t>(-1))
            ConstructItems<const T&>(index, 1, value);
    }

private:
    template <class Arg> void ConstructItems(uint32_t index, uint32_t count, Arg&& value);
};

// src: PC_PDB_2019 0x140b755a0
template <class T, class Allocator>
template <class U, class OtherAllocator>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const
{
    if (arDestArray.size >= this->size)
    {
        struct Iterator { const T* rz_it; };
        Iterator it = { this->begin() };
        const T* last = this->end();
        uint32_t copyIndex = 0;
        for (; it.rz_it != last; ++it.rz_it)
            arDestArray[copyIndex++] = *it.rz_it;
        arDestArray.SetSize(this->size);
        return true;
    }

    if (!arDestArray.Reserve(this->size))
        return false;

    const uint32_t destSize = arDestArray.size;
    struct Iterator2 { const T* rz_it; };
    Iterator2 it2 = { this->begin() };
    const T* last2 = this->end();
    uint32_t appendIndex = 0;
    for (; it2.rz_it != last2; ++it2.rz_it)
    {
        if (appendIndex < destSize)
            arDestArray[appendIndex++] = *it2.rz_it;
        else
            arDestArray.Append(*it2.rz_it);
    }
    return true;
}

template bool BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::
    CopyTo<BSPlatform::BSUserContent, BSTArrayHeapAllocator>(
        BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_BSPlatform_BSUserContent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b77020  game/interface/menus/MainMenu_ModManager.cpp:3770
namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_ctor {
// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kManagedBit = 0x40
    };

    Value(const Value& other);
    bool IsManaged() const { return (type & kManagedBit) != 0; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};
} }

void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);

inline Scaleform::GFx::Value::Value(const Value& other) :
    objectInterface(0),
    type(other.type),
    value(other.value),
    dataAux(other.dataAux)
{
    if (other.IsManaged()) {
        objectInterface = other.objectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(objectInterface, this, value.data);
    }
}

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;  // 00
};

class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback() {}
    virtual void operator()(uint8_t button) = 0;
};

namespace ModManager {
struct DeleteLibraryMod_ConfirmCallback : public IMessageBoxCallback
{
    DeleteLibraryMod_ConfirmCallback(const Scaleform::GFx::Value& modEntry);
    virtual void operator()(uint8_t button);

    Scaleform::GFx::Value entry;  // 10
};

// src: RTTI (ModManager::DeleteLibraryMod_ConfirmCallback)
DeleteLibraryMod_ConfirmCallback::DeleteLibraryMod_ConfirmCallback(const Scaleform::GFx::Value& aDeleteMod) :
    entry(aDeleteMod)
{
}
}
}   // namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_ctor

// @f4 0x140b77410  game/interface/menus/MainMenu_ModManager.cpp:698
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_SavedGFxValueRequest_ctor {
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

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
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

// Makes the request and keeps a copy of the movie value.  src: PC_PDB_2019 0x140b77410
ModManager::SavedGFxValueRequest::SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value,
                                                   const char* aAffectedContent)
    : AsyncModRequest(aType, aID, aAffectedContent), _Value(value)
{
}
}   // namespace ns_ModManager_SavedGFxValueRequest_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b78010  game/interface/menus/MainMenu_ModManager.cpp:699
namespace ns_ModManager_SavedGFxValueRequest_dtor {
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

namespace ModManager {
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
}   // namespace ns_ModManager_SavedGFxValueRequest_dtor

// @f4 0x140b79820  game/interface/menus/MainMenu_ModManager.cpp:417
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DownloadedTextureData_FreeTexture {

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
namespace ModManager {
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
    extern Scaleform::GFx::Value ModManager_ModsDataMap;
}

// Frees the texture; when it was waiting to be freed, first marks its image in the movie as not loaded.
// src: PC_PDB_2019 0x140b79820
void ModManager::DownloadedTextureData::FreeTexture()
{
    if (_Usage == kUnused) {
        Scaleform::GFx::Value modDataObj;
        if (ModManager_ModsDataMap.IsObject() && ModManager_ModsDataMap.GetMember(_SFTexture.GetTextureName(), &modDataObj)) {
            modDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(0u));
        }
    }
    _Usage = kFreed;
    _UserCount = 0;
    _SFTexture.ReleaseTexture();
}
}   // namespace ns_ModManager_DownloadedTextureData_FreeTexture
#pragma pop_macro("SF_INLINE")

// @f4 0x142a862c0  game/interface/menus/MainMenu_ModManager.cpp:81
namespace ns_init_bModShowDownloadInsteadOfInstallLimit {
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);
}   // namespace ns_init_bModShowDownloadInsteadOfInstallLimit

// @f4 0x142a86320  game/interface/menus/MainMenu_ModManager.cpp:67
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);

// @f4 0x142a86460  game/interface/menus/MainMenu_ModManager.cpp:70
namespace ns_init_sBNetDeveloperUsername {
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
}   // namespace ns_init_sBNetDeveloperUsername

// @f4 0x142a864c0  game/interface/menus/MainMenu_ModManager.cpp:66
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");

// @f4 0x142a86520  game/interface/menus/MainMenu_ModManager.cpp:68
namespace ns_init_sModsInstallDirectory {
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
}   // namespace ns_init_sModsInstallDirectory

// @f4 0x142a865d0  game/interface/menus/MainMenu_ModManager.cpp:80
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);

// @f4 0x142a86630  game/interface/menus/MainMenu_ModManager.cpp:74
namespace ns_init_uNumFramesBeforeImageRelease {
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
}   // namespace ns_init_uNumFramesBeforeImageRelease

// @f4 0x142bcdf30
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);

// @f4 0x142bcdf70
namespace ns_atexit_bTESTGameDataWait {
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
}   // namespace ns_atexit_bTESTGameDataWait

// @f4 0x142bcdfb0
// src: PC_PDB_2019 0x142a86380: fEULATimeOutSeconds. One definition, two functions: its dynamic initializer 0x142a86380 and its atexit
// destructor 0x142bcdfb0.
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);

// @f4 0x142bcdff0
// src: PC_PDB_2019 0x142a863f0: fModLimitVisibilityThreshold. One definition, two functions: its dynamic initializer 0x142a863f0 and its atexit
// destructor 0x142bcdff0.
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);

// @f4 0x142bce030
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");

// @f4 0x142bce070
namespace ns_atexit_sModsDownloadDirectory {
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
}   // namespace ns_atexit_sModsDownloadDirectory

// @f4 0x142bce0b0
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");

// @f4 0x142bce2d0
namespace ns_atexit_uModLimitRefreshFrameCount {
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
}   // namespace ns_atexit_uModLimitRefreshFrameCount

// @f4 0x142bce310
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
