// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <functional>
#include <new>

// @f4 0x140b659a0  game/interface/menus/MainMenu_ModManager.cpp:1312
namespace ns_ModManager_ShowPlatformModLimit {
// src: PC_PDB_2019 0x140b659a0 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; virtual slots without a name are named by their vtable offset)

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMember(void*, const char*, const Value&, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Boolean = 2,
                VT_Number = 5,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                bool BValue;
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

namespace ModManagerPluginUtility
{
    unsigned int GetNumberOfModsInDataFolder();
}

namespace ModManager
{
    void ShowPlatformModLimit(Scaleform::GFx::Value* apCategoryObject);
}

// .data globals of the game with no name in the shared map:
extern bool bModShowDownloadInsteadOfInstallLimit_uValue_str;           // a .data byte tested twice: when set, the count is ModManager_NumEffectiveDownloadsG and the limit is shown
extern unsigned int ModManager_NumEffectiveDownloadsG;   // a .data dword read as the count when that byte is set
extern float fModLimitVisibilityThreshold_uValue_str;          // a .data float (0.85 in the executable) the count's fraction is compared with

// src: PC_PDB_2019 0x140b659a0
void ModManager::ShowPlatformModLimit(Scaleform::GFx::Value* apCategoryObject)
{
    bool bLimitExist = false;
    if (apCategoryObject)
    {
        double dModCount;
        if (bModShowDownloadInsteadOfInstallLimit_uValue_str)
            dModCount = static_cast<double>(ModManager_NumEffectiveDownloadsG);
        else
            dModCount = static_cast<double>(ModManagerPluginUtility::GetNumberOfModsInDataFolder());

        if (bModShowDownloadInsteadOfInstallLimit_uValue_str)
            bLimitExist = true;
        else
            bLimitExist = dModCount / 4294967295.0 >= fModLimitVisibilityThreshold_uValue_str;   // the count over the constant 4294967295.0; fast math multiplies by its reciprocal

        if (bLimitExist)
        {
            apCategoryObject->SetMember("modCount", Scaleform::GFx::Value(dModCount));
            apCategoryObject->SetMember("modLimit", Scaleform::GFx::Value(4294967295.0));
        }
    }
    apCategoryObject->SetMember("modLimitExist", Scaleform::GFx::Value(bLimitExist));
}
}   // namespace ns_ModManager_ShowPlatformModLimit

// @f4 0x140b70390  game/interface/menus/MainMenu_ModManager.cpp:2532
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ModManager_HandleAsyncCallbackResults {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {
class Movie;

// src: Scaleform GFx 4 SDK (names of the value types and accessors)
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
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* result, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count, bool displayObject);
        unsigned GetArraySize(void* object) const;
        bool GetElement(void* object, unsigned index, Value* value) const;
        bool PushBack(void* object, const Value& value);
        bool RemoveElements(void* object, unsigned index, int count);
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);
        Movie* GetMovie() const { return pMovieRoot; }

    private:
        void* vtable;
        Movie* pMovieRoot;
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = value; }
    Value(int value) : pObjectInterface(nullptr), Type(VT_Int) { mValue.IValue = value; }
    Value(unsigned value) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.UIValue = value; }
    Value(double value) : pObjectInterface(nullptr), Type(VT_Number) { mValue.NValue = value; }
    Value(const char* value) : pObjectInterface(nullptr), Type(VT_String) { mValue.pString = value; }
    Value(const Value& other) : pObjectInterface(nullptr), Type(other.Type), mValue(other.mValue), DataAux(other.DataAux) {
        if (other.IsManagedValue()) {
            AcquireManagedValue(other);
        }
    }
    // @f4-second-body 0x140a01aa0
    const Value& operator=(const Value& other) {
        if (this != &other) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = other.Type;
            mValue = other.mValue;
            DataAux = other.DataAux;
            if (other.IsManagedValue()) {
                AcquireManagedValue(other);
            }
        }
        return *this;
    }
    ~Value() { ChangeType(VT_Undefined); }

    void SetInt(int value) {
        ChangeType(VT_Int);
        mValue.IValue = value;
    }
    void SetNull() { ChangeType(VT_Null); }

    ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const { return GetType() >= VT_Object && GetType() <= VT_Closure; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool GetBool() const { return mValue.BValue; }
    unsigned GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    Movie& GetMovie() const { return *pObjectInterface->GetMovie(); }

    bool GetMember(const char* name, Value* result) const {
        return pObjectInterface->GetMember(mValue.pData, name, result, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) {
        return pObjectInterface->Invoke(mValue.pData, result, method, args, count, IsDisplayObject());
    }
    bool Invoke(const char* method, Value* result = nullptr) { return Invoke(method, result, nullptr, 0); }

    unsigned GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool GetElement(unsigned index, Value* value) const { return pObjectInterface->GetElement(mValue.pData, index, value); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool RemoveElements(unsigned index, int count = -1) { return pObjectInterface->RemoveElements(mValue.pData, index, count); }
    bool ClearElements() { return RemoveElements(0); }

private:
    union ValueUnion {
        int IValue;
        unsigned UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& other) {
        pObjectInterface = other.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }
    void ChangeType(ValueType type) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = type;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateArray(Value* value);
};
}
}

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : item(other.item) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *item; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }
protected:
    const T* item;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    T& operator*() const { return *const_cast<T*>(this->item); }
    BSTArrayIterator& operator++() {
        ++this->item;
        return *this;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned reserve) {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), reserve, sizeof(T));
    }
    ~BSTArray() { Clear(); }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? nullptr : Items()); }
    BSTArrayIterator<T> end() { return GetIterator(size); }
    T& operator[](unsigned i) { return Items()[i]; }
    unsigned GetSize() const { return size; }
    int Find(const T& value) const {
        int index = -1;
        unsigned i = 0;
        if (size) {
            const T* items = static_cast<const T*>(this->data);
            for (; i < size && index == -1; ++i, ++items) {
                if (*items == value) {
                    index = i;
                }
            }
        }
        return index;
    }
    // @f4-second-body 0x140b791a0
    unsigned Add(const T& value) {
        unsigned index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, this->capacity, sizeof(T));
        }
        if (index != static_cast<unsigned>(-1)) {
            new (Items() + index) T(value);
        }
        return index;
    }
    void Remove(unsigned index, unsigned count = 1) {
        if (size == count) {
            Clear(false);
        } else {
            DestructItems(index, count);
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
    // @f4-second-body 0x140b79d90
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> item) {
        const unsigned index = GetIndex(item);
        Remove(index);
        return GetIterator(index);
    }
    void Clear(bool releaseBuffer = true) {
        if (this->data) {
            DestructItems(0, size);
            if (releaseBuffer) {
                this->Deallocate();
            }
            size = 0;
        }
    }

private:
    T* Items() { return static_cast<T*>(this->data); }
    unsigned GetIndex(BSTArrayIterator<T> item) { return static_cast<unsigned>(&*item - Items()); }
    BSTArrayIterator<T> GetIterator(unsigned index) { return BSTArrayIterator<T>(size == 0 ? nullptr : Items() + index); }
    void DestructItems(unsigned first, unsigned count) {
        T* items = Items() + first;
        for (unsigned i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

inline void* AllocateBytes(uint64_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

// The string's heap policy: the buffer comes from the engine's memory manager.
template <class Char, int Length>
class DynamicMemoryManagementPol {
protected:
    // @f4-second-body 0x140043110
    uint64_t Allocate(uint64_t size, Char*& buffer) {
        if (size > static_cast<uint64_t>(-1) / sizeof(Char)) {
            size = static_cast<uint64_t>(-1) / sizeof(Char);
        }
        buffer = static_cast<Char*>(AllocateBytes(size * sizeof(Char)));
        return buffer ? size : 0;
    }
    void Deallocate(Char*& buffer) {
        Char* memory = buffer;
        if (memory) {
            MemoryManager::Instance().Deallocate(memory, false);
            buffer = nullptr;
        }
    }
};

// The string's in-place policy: the buffer is part of the string.
template <class Char, int Length>
class FixedLengthMemoryManagementPol {
protected:
    uint64_t Allocate(uint64_t, Char*& buffer) {
        buffer = storage;
        return Length;
    }
    void Deallocate(Char*& buffer) { buffer = nullptr; }

private:
    Char storage[Length];
};

template <class Char, int Length, template <class, int> class MemoryManagementPol>
class BSStringT : public MemoryManagementPol<Char, Length> {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}
    ~BSStringT() { this->Deallocate(data); }
    const Char* c_str() const { return data ? data : ""; }

    // @f4-second-body 0x14006e490
    // @f4-second-body 0x140046b70
    int SPrintF(const Char* format, ...) {
        va_list arguments;
        va_start(arguments, format);
        return VSPrintF(format, arguments);
    }

    // @f4-second-body 0x14006e520
    int VSPrintF(const Char* format, va_list arguments) {
        Char buffer[MaxFormatLength];
        if (strlen(format) > MaxFormatLength) {
            const_cast<Char*>(format)[MaxFormatLength - 1] = 0;
        }
        const int written = vsprintf_s(buffer, format, arguments);
        Set(buffer);
        return written;
    }

    // @f4-second-body 0x140044040
    // @f4-second-body 0x14003b0a0
    bool Set(const Char* string, uint64_t size = 0) {
        uint64_t newLength = string ? strlen(string) : 0;
        if (size == 0) {
            size = newLength + 1;
        } else {
            ++size;
        }
        Char* oldData = data;
        if (size > capacity) {
            capacity = LimitLength(this->Allocate(size, data));
            if (capacity < size) {
                size = capacity;
            }
        }
        if (size <= newLength) {
            newLength = size - 1;
        }
        if (data) {
            if (string) {
                if (capacity >= 1) {
                    const uint64_t copied = capacity < newLength ? capacity : newLength;
                    CopyCharacters(data, copied, string, newLength);
                    data[newLength] = 0;
                    length = LimitLength(newLength);
                } else {
                    length = 0;
                }
            } else if (size) {
                data[0] = 0;
                length = 0;
            } else {
                data = nullptr;
                length = 0;
                capacity = 0;
            }
            if (oldData != data) {
                this->Deallocate(oldData);
            }
        }
        return newLength != 0;
    }

private:
    enum { MaxFormatLength = 4096, MaxLength = 0xffff };

    static unsigned short LimitLength(uint64_t value) {
        return value <= MaxLength ? static_cast<unsigned short>(value) : static_cast<unsigned short>(MaxLength);
    }
    static void CopyCharacters(Char* destination, uint64_t size, const Char* source, uint64_t count) {
        if (source + count > destination && destination + size > source) {
            memmove_s(destination, size, source, count);
        } else {
            memcpy_s(destination, size, source, count);
        }
    }

    Char* data;
    unsigned short length;
    unsigned short capacity;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
typedef BSStringT<char, 260, FixedLengthMemoryManagementPol> BSFilePath;
template <> BSTArray<BSString>::~BSTArray();

template <class T>
inline T Clamp(T value, T minimum, T maximum) {
    value = value > minimum ? value : minimum;
    return value < maximum ? value : maximum;
}

class BSSystemFile {
public:
    enum AccessMode { ReadOnly, WriteOnly };
    enum OpenMode { OpenExisting, CreateAlways = 2 };
    enum ErrorCode { FileOK };
    static ErrorCode DeleteFileA(const char* path);
};
class BSStorage {
public:
    virtual ~BSStorage();
private:
    unsigned char storageState[0x10];
};
class BSSystemFileStorage : public BSStorage {
public:
    BSSystemFileStorage(const char* path, BSSystemFile::AccessMode access, BSSystemFile::OpenMode mode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
private:
    unsigned char fileState[0x20];
};
namespace BTar {
enum Result { Success, InvalidArchive, InvalidMember, OpenFailed, ReadFailed, WriteFailed, SizeLimit };
Result Extract(const BSStorage& source, const char* output, const BSScrapArray<BSFixedString>* allowed,
               BSStorage* manifest);
}
class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    const char* GetDataPath() const { return dataPath; }
private:
    unsigned char systemPaths[0x44c];
    char dataPath[260];
};
class BSSystemUtility {
public:
    virtual ~BSSystemUtility();
    virtual void GetAuthID(const char*& id, uint64_t& size);
    static BSSystemUtility& QInstance();
};

namespace BSPlatform {
enum BNetResult {
    Ok = 0, ImageError = 4, ModNotFound = 13, DownloadCancelled = 15, ModRequestFailed = 16,
    AccountNotFound = 107, AccountNotLinked = 108, NeedsEULA = 110, AccountAlreadyExists = 120,
    LoginRequired = 149, ReportAlreadySent = 179, ReportAccepted = 182, ModDeleted = 269,
    ModDownloadFailed = 276, ImageUnavailable = 279, InProgress = 325
};
class BSUserContent {
public:
    enum DLC { NoDLC };

    BSUserContent(const BSUserContent&);
    ~BSUserContent();
    bool IsDownloadable() const;
    void GetRequiredMods(BSTArray<BSString>&) const;
    void GetRequiredDLC(BSTArray<DLC>&) const;
    const char* GetReleaseNoteDescription(unsigned index) const;
    const char* GetDetailedImageURL(unsigned index) const;
    uint64_t GetDetailedImageSize(unsigned index) const;
    const char* GetLatestReleaseNote() const { return GetReleaseNoteDescription(version - 1); }
    const char* GetTitle() const { return title.c_str(); }
    int GetFavorites() const { return favorites; }
    int GetDownloads() const { return downloads; }
    const char* GetDescription() const { return description.c_str(); }
    const char* GetContentID() const { return contentId.c_str(); }
    int GetVersion() const { return version; }
    unsigned GetDetailedImageCount() const { return detailedImageCount; }

    uint64_t flags;
    BSString title;
    BSString description;
    BSString author;
    BSString thumbnailURL;
    BSString contentId;
    unsigned char publicationData[0x28];
    int version;
    unsigned char versionData[0x1c];
    int favorites;
    int downloads;
    unsigned char taglineData[0x30];
    unsigned detailedImageCount;
    unsigned char metadata[0x7c];
};
class BSBethesdaPlatform {
public:
    static BSBethesdaPlatform* QInstance();
    bool IsLoggedIn(bool) const;
    float GetRequestProgress(uint64_t request) const;
    uint64_t GetUGCAsync(const char* id, std::function<void(BNetResult, uint64_t, const BSUserContent&)> callback);
};
}
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
inline BSPlatform::BSBethesdaPlatform* BSPlatform::BSBethesdaPlatform::QInstance() { return BSTSingletonSDMBase_pinstanceS_BSPlatform; }
using Scaleform::GFx::Value;

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& movie, Value* value, const char* string);
}

class TESFile {
public:
    bool GetChecked() const;
};
class TESDataHandler {
public:
    TESFile* GetListFile(const char* name);
};
using namespace BSPlatform;

namespace ModManagerPluginUtility {
void GetManifestFilepath(Value& dataObj, BSFixedString& path);
void GetPluginFilesFromManifest(const BSSystemFileStorage& manifest, BSScrapArray<BSFixedString>& files);
}

namespace ModManager {
enum ASYNC_REQUEST_TYPE : unsigned {
    NoRequest, Login, CreateAccount, LinkedLogin, StandardLogin, Subscribe, Unsubscribe, Follow, Unfollow, Rate,
    Report, Download, Link, Unlink, QuickAccount, SearchCategory, FetchSubscribed, FetchDetails,
    FetchDependency, Thumbnail, DetailedImage, GetEULA, FetchLegalDocument, FetchBlacklist, FetchEmail
};
struct AsyncModRequest {
    virtual ~AsyncModRequest();
    uint64_t requestId;
    ASYNC_REQUEST_TYPE type;
    BNetResult result;
    const char* contentId;
};
struct DownloadModRequest : AsyncModRequest {
    const char* archivePath;
    const char* GetArchivePath() const { return archivePath ? archivePath : ""; }
};
struct DownloadImageRequest : AsyncModRequest {
    const char* textureName;
    unsigned char imageData[0x14];
    unsigned loadState;
    const char* GetTextureName() const { return textureName ? textureName : ""; }
};
struct GetIntRequest : AsyncModRequest {
    unsigned value;
};
struct StringStringRequest : AsyncModRequest {
    const char* first;
    const char* second;
};
struct CategorySearchRequest : AsyncModRequest {
    unsigned category;
    BSTArray<BSUserContent> entries;
};
struct GetDetailsRequest : AsyncModRequest {
    BSUserContent content;
    int localVersion;
};
struct GetDependencyRequest : GetDetailsRequest {
    GetDependencyRequest(ASYNC_REQUEST_TYPE type, uint64_t requestId, BSUserContent parentContent, const char* dependencyId);
    BSUserContent parentContent;
};
struct LegalDocument {
    unsigned id;
    unsigned char documentData[0x3c];
};
struct SavedGFxValueRequest : AsyncModRequest { Value value; };
inline const char* SettingString(const Setting& setting) { return setting.uValue.str; }
inline const char* OptionalString(const char* string) { return string ? string : ""; }

bool AttemptLogin(const char* email, const char* password, bool linked);
void DoLinkedLogin();
void LinkAccount();
void ReturnToLoginAfterFailure(BNetResult result, ASYNC_REQUEST_TYPE type);
void ShowSpinnerText(const char* text);
void PopulateEmail(const char* email);
void PopulateEULA(bool accepted);
void ShowDetailsPageError(const char* text, ASYNC_REQUEST_TYPE type = NoRequest, BNetResult result = InProgress);
void StartCategoryRefresh(unsigned category);
void StartModDownload(Value&);
bool InstallMod_NoUpdate(Value&);
void DoDeleteMod(Value&);
void SetLoadedPlugins(bool refresh);
void LoadThumbnail(Value&);
void LoadDetailedImage(Value&, const char*);
void PopulateLibraryPluginList();
void UninstallBlacklistedMods();
bool WaitingOnAsyncTask(ASYNC_REQUEST_TYPE type);
void AddAsyncRequest_NoCreate(AsyncModRequest*);
void AddDataEntries(BSTArray<BSUserContent>& entries, Value& category);
void AddModInfoToMap(const BSUserContent&);
void GetUGCCallbackFn(BNetResult, uint64_t, const BSUserContent&);
void HandleAsyncCallbackResults();
}


extern BSReadWriteLock ModManager_AsyncLogLock;
extern BSTArray<ModManager::AsyncModRequest*> ModManager_AsyncRequestLog;
extern BSTArray<ModManager::AsyncModRequest*> ModManager_PendingRequests;
extern BSReadWriteLock ModManager_LoadImageLock;
extern BSTArray<ModManager::DownloadImageRequest*> ModManager_PendingImageLoads;
extern Value ModManager_ManagerObj;
extern Value ModManager_LoginObj;
extern Value ModManager_LibraryPluginArray;
extern Value ModManager_ModsCategoryArray;
extern Value ModManager_ModsDataMap;
extern Value ModManager_BlacklistedMods;
extern unsigned ModManager_NumEffectiveDownloadsG;
extern unsigned ModManager_QueuedActions;
extern unsigned ModManager_ModDataInitState;
extern bool ModManager_IsAccountLinked;
extern bool ModManager_bNeedEula;
extern bool ModManager_bLoginNeedsLink;
extern bool ModManager_bAutoAcceptEula;
extern bool ModManager_bDoUnamePassLoginAfterEula;
extern SettingT<INISettingCollection> sBNetDeveloperEmail;
extern SettingT<INISettingCollection> sModsInstallDirectory;
extern SettingT<INISettingCollection> sModsDownloadDirectory;
extern SettingT<INISettingCollection> sBNetDeveloperUsername;
// Whether a failed thumbnail or detailed image may be requested once more.
static bool retryImageAfterError_MainMenu_ModManager = true;
static bool retryImageAfterError_MainMenu_ModManager_ModManager_HandleAsyncCallbackResults = true;
extern const char* ModManager_strLastUsername;
extern const char* ModManager_strLastPassword;
extern BSTArray<ModManager::LegalDocument> ModManager_LegalDocsA;
extern BSTArray<bool> ModManager_DocsAcceptedA;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie*, Value*, const char*, const Value*, unsigned);
extern "C" const char* BSPlatform_BSBethesdaPlatform_GetBNetResultString(BNetResult);

// src: PC_PDB_2019 0x140b70390
void ModManager::HandleAsyncCallbackResults() {
    ModManager_AsyncLogLock.LockForWrite();

    unsigned pendingDownloads = 0;
    for (auto it = ModManager_AsyncRequestLog.begin(); it != ModManager_AsyncRequestLog.end();) {
        AsyncModRequest* request = *it;
        bool removeRequest = false;
        bool returnToLogin = true;
        Value dataObj;
        if (request) {
            ModManager_ModsDataMap.GetMember(request->contentId, &dataObj);
            if (!dataObj.IsObject()) {
                ModManager_BlacklistedMods.GetMember(request->contentId, &dataObj);
            }

            if (request->type == Download && !dataObj.IsUndefined()) {
                auto* download = static_cast<DownloadModRequest*>(request);
                if (request->result == InProgress) {
                    ++pendingDownloads;
                    Value prevProgress;
                    dataObj.GetMember("downloadProgress", &prevProgress);
                    const unsigned percentage = Clamp(static_cast<unsigned>(std::floor(
                        BSBethesdaPlatform::QInstance()->GetRequestProgress(request->requestId) / 0.95f)), 0u, 100u);
                    if (!prevProgress.IsUInt() || percentage > prevProgress.GetUInt()) {
                        dataObj.SetMember("downloadProgress", Value(percentage));
                    }
                    ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                } else if (request->result == Ok) {
                    removeRequest = true;
                    BSFixedString strmanifestName;
                    ModManagerPluginUtility::GetManifestFilepath(dataObj, strmanifestName);
                    BSSystemFile::DeleteFileA(strmanifestName.QString());
                    BTar::Result extractResult = BTar::Success;
                    {
                        BSSystemFileStorage sourceFile(download->GetArchivePath(), BSSystemFile::ReadOnly, BSSystemFile::OpenExisting);
                        BSSystemFileStorage manifestFile(strmanifestName.QString(), BSSystemFile::WriteOnly, BSSystemFile::CreateAlways);
                        if (sourceFile.IsGood() && manifestFile.IsGood()) {
                            BSFilePath strExtractPath;
                            strExtractPath.SPrintF("%s%s", BSGameDataSystemUtility::QInstance().GetDataPath(), SettingString(sModsInstallDirectory));
                            extractResult = BTar::Extract(sourceFile, strExtractPath.c_str(), nullptr, &manifestFile);
                        }
                    }
                    BSSystemFile::DeleteFileA(download->GetArchivePath());
                    if (extractResult != BTar::Success) {
                        Value undefinedVal;
                        dataObj.SetMember("downloadProgress", undefinedVal);
                        DoDeleteMod(dataObj);
                        ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                        switch (extractResult) {
                        case BTar::InvalidArchive:
                        case BTar::InvalidMember:
                            ShowDetailsPageError("$DetailsPageError_ExtractInvalidMod");
                            break;
                        case BTar::OpenFailed:
                        case BTar::ReadFailed:
                        case BTar::WriteFailed:
                            ShowDetailsPageError("$DetailsPageError_Generic");
                            break;
                        case BTar::SizeLimit:
                            ShowDetailsPageError("$DetailsPageError_ModTooLarge");
                            break;
                        }
                    } else {
                        InstallMod_NoUpdate(dataObj);
                        Value undefinedVal;
                        dataObj.SetMember("downloadProgress", undefinedVal);
                        dataObj.SetMember("update_wasDisabled", undefinedVal);
                        dataObj.SetMember("downloaded", Value(true));
                        dataObj.SetMember("needsUpdate", Value(false));
                        ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                        SetLoadedPlugins(true);
                    }
                } else {
                    switch (request->result) {
                    case DownloadCancelled:
                        break;
                    case ModDeleted:
                        ShowDetailsPageError("$DetailsPageError_ModDeleted");
                        break;
                    case ModDownloadFailed:
                        ShowDetailsPageError("$DetailsPageError_ModDownloadFail");
                        break;
                    default:
                        ShowDetailsPageError("$DetailsPageError_Generic", Download, request->result);
                        break;
                    }
                    BSSystemFile::DeleteFileA(download->GetArchivePath());
                    DoDeleteMod(dataObj);
                    Value undefinedVal;
                    dataObj.SetMember("downloadProgress", undefinedVal);
                    ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                    returnToLogin = false;
                    removeRequest = true;
                }
            } else if ((request->type == Thumbnail || request->type == DetailedImage)
                    && static_cast<DownloadImageRequest*>(request)->loadState == 4) {
                if (request->type == Thumbnail && dataObj.IsObject()) {
                    dataObj.SetMember("imageLoadState", Value(0u));
                } else if (request->type == DetailedImage) {
                    Value detailImagesArray;
                    Value detailImagesData;
                    dataObj.GetMember("detailedImages", &detailImagesArray);
                    const unsigned count = detailImagesArray.IsArray() ? detailImagesArray.GetArraySize() : 0;
                    for (unsigned i = 0; i < count; ++i) {
                        Value tempVal;
                        detailImagesArray.GetElement(i, &detailImagesData);
                        detailImagesData.GetMember("imageTextureName", &tempVal);
                        if (_stricmp(tempVal.GetString(), static_cast<DownloadImageRequest*>(request)->GetTextureName()) == 0) {
                            detailImagesData.SetMember("imageLoadState", Value(0u));
                        }
                    }
                }
                returnToLogin = false;
                removeRequest = true;
            } else if (request->result != InProgress && (!request->contentId || !dataObj.IsUndefined())) {
                removeRequest = true;
                switch (request->type) {
                case Login:
                case StandardLogin:
                    if (request->result == Ok) {
                        if (!ModManager_IsAccountLinked && ModManager_bLoginNeedsLink) {
                            ModManager_bLoginNeedsLink = false;
                            LinkAccount();
                        }
                        ShowSpinnerText("$Waiting for data...");
                        ModManager_QueuedActions |= 2;
                    } else if (request->result == NeedsEULA) {
                        ModManager_bDoUnamePassLoginAfterEula = true;
                        ModManager_bAutoAcceptEula = false;
                        PopulateEULA(false);
                        returnToLogin = false;
                    }
                    break;
                case CreateAccount:
                    if (request->result == Ok) {
                        ModManager_IsAccountLinked = true;
                        ShowSpinnerText("$Waiting for data...");
                        ModManager_QueuedActions |= 2;
                    } else if (request->result == AccountNotFound || request->result == AccountNotLinked) {
                        ModManager_bAutoAcceptEula = true;
                        ModManager_IsAccountLinked = false;
                        PopulateEmail(SettingString(sBNetDeveloperEmail));
                        returnToLogin = false;
                    } else if (request->result == NeedsEULA) {
                        ModManager_bAutoAcceptEula = false;
                        ModManager_bDoUnamePassLoginAfterEula = false;
                        returnToLogin = false;
                        PopulateEULA(false);
                    }
                    break;
                case LinkedLogin:
                    if (request->result == Ok) {
                        ModManager_IsAccountLinked = true;
                        if (ModManager_bNeedEula) {
                            PopulateEULA(false);
                        } else if (ModManager_bAutoAcceptEula) {
                            DoLinkedLogin();
                        }
                    } else {
                        if (request->result == AccountNotFound || request->result == AccountNotLinked || request->result == LoginRequired) {
                            if (BSBethesdaPlatform::QInstance()->IsLoggedIn(true)) {
                                ShowSpinnerText("$Waiting for data...");
                                ModManager_QueuedActions |= 2;
                            } else {
                                ReturnToLoginAfterFailure(request->result, request->type);
                            }
                            returnToLogin = false;
                        }
                    }
                    break;
                case GetEULA:
                    if (request->result == Ok) {
                        PopulateEULA(true);
                    }
                    break;
                case Subscribe: {
                    Value undefinedVal;
                    dataObj.SetMember("subscribeSyncing", undefinedVal);
                    if (request->result == Ok) {
                        dataObj.SetMember("subscribed", Value(true));
                        StartCategoryRefresh(3);
                        StartModDownload(dataObj);
                    } else if (request->result == ModRequestFailed || request->result == ModNotFound) {
                        ShowDetailsPageError("$DetailsPageError_Generic", request->type, request->result);
                        returnToLogin = false;
                    }
                    ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                    break;
                }
                case Unsubscribe: {
                    Value undefinedVal;
                    dataObj.SetMember("subscribeSyncing", undefinedVal);
                    if (request->result == Ok || request->result == ModRequestFailed) {
                        dataObj.SetMember("subscribed", Value(false));
                        StartCategoryRefresh(3);
                        DoDeleteMod(dataObj);
                        returnToLogin = false;
                    } else if (request->result == ModNotFound) {
                        ShowDetailsPageError("$DetailsPageError_Generic", request->type, request->result);
                        returnToLogin = false;
                    }
                    ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                    break;
                }
                case Follow:
                case Unfollow:
                    if (request->result == Ok) {
                        dataObj.SetMember("followed", Value(request->type == Follow));
                        StartCategoryRefresh(4);
                    } else if (request->result == ModRequestFailed || request->result == ModNotFound) {
                        ShowDetailsPageError("$DetailsPageError_Generic", request->type, request->result);
                        returnToLogin = false;
                    }
                    dataObj.SetMember("followSyncing", Value(false));
                    ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                    break;
                case Rate:
                    if (request->result == Ok) {
                        Value newRatingVal;
                        dataObj.GetMember("tempRating", &newRatingVal);
                        dataObj.SetMember("rating", Value(newRatingVal.GetNumber()));
                        ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                    } else if (request->result == ModRequestFailed || request->result == ModNotFound) {
                        ShowDetailsPageError("$DetailsPageError_Generic", request->type, request->result);
                        returnToLogin = false;
                    }
                    break;
                case Report:
                    if (request->result == Ok) {
                        dataObj.SetMember("reported", Value(true));
                    } else if (request->result == ModRequestFailed || request->result == ModNotFound) {
                        ShowDetailsPageError("$DetailsPageError_Generic", request->type, request->result);
                        returnToLogin = false;
                    }
                    dataObj.SetMember("reportSyncing", Value(false));
                    ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                    break;
                case QuickAccount:
                    if (request->result == Ok) {
                        LinkAccount();
                    } else if (request->result == AccountAlreadyExists) {
                        ModManager_bAutoAcceptEula = false;
                        ModManager_LoginObj.Invoke("HideSpinner");
                        Value arg;
                        arg = Value(SettingString(sBNetDeveloperUsername));
                        ModManager_LoginObj.Invoke("ShowLoginScreen", nullptr, &arg, 1);
                        returnToLogin = false;
                    } else if (request->result == NeedsEULA) {
                        ModManager_bNeedEula = true;
                        LinkAccount();
                        returnToLogin = false;
                    } else {
                        ModManager_LoginObj.Invoke("HideSpinner");
                        Value args[2];
                        args[0] = static_cast<SavedGFxValueRequest*>(request)->value;
                        args[1] = Value(BSPlatform_BSBethesdaPlatform_GetBNetResultString(request->result));
                        ModManager_LoginObj.Invoke("ShowNewAccountPage", nullptr, args, 2);
                    }
                    break;
                case SearchCategory: {
                    if (request->result != Ok) {
                        break;
                    }
                    auto* search = static_cast<CategorySearchRequest*>(request);
                    const unsigned category = search->category;
                    Value categoryObj, entryArray, currModObj, isLoadedVal;
                    ModManager_ModsCategoryArray.GetElement(category, &categoryObj);
                    categoryObj.GetMember("loaded", &isLoadedVal);
                    categoryObj.GetMember("entries", &entryArray);
                    bool updateCategory = entryArray.GetArraySize() || (isLoadedVal.IsBool() && isLoadedVal.GetBool());
                    entryArray.RemoveElements(0, -1);
                    AddDataEntries(search->entries, entryArray);
                    categoryObj.SetMember("loaded", Value(true));
                    switch (category) {
                    case 1: {
                        Value searchCategoryVal;
                        searchCategoryVal.SetInt(entryArray.GetArraySize() ? 1 : -1);
                        ModManager_ManagerObj.Invoke("onModSearchReturned", nullptr, &searchCategoryVal, 1);
                        break;
                    }
                    case 3:
                        for (auto entry = search->entries.begin(); entry != search->entries.end(); ++entry) {
                            if (ModManager_ModsDataMap.GetMember((*entry).contentId.c_str(), &currModObj)) {
                                currModObj.SetMember("subscribed", Value(true));
                            }
                        }
                        categoryObj.SetMember("modLimitExist", Value(false));
                        break;
                    case 4:
                        for (auto entry = search->entries.begin(); entry != search->entries.end(); ++entry) {
                            if (ModManager_ModsDataMap.GetMember((*entry).contentId.c_str(), &currModObj)) {
                                currModObj.SetMember("followed", Value(true));
                            }
                        }
                        break;
                    case 5:
                        for (auto entry = search->entries.begin(); entry != search->entries.end(); ++entry) {
                            if (ModManager_ModsDataMap.GetMember((*entry).contentId.c_str(), &currModObj)) {
                                currModObj.SetMember("authored", Value(true));
                            }
                        }
                        break;
                    case 0: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
                    case 16: case 17: case 18:
                        break;
                    default:
                        updateCategory = true;
                        break;
                    }
                    if (updateCategory) {
                        Value categoryVal(search->category);
                        ModManager_ManagerObj.Invoke("onDataCategoryUpdate", nullptr, &categoryVal, 1);
                    }
                    break;
                }
                case FetchSubscribed: {
                    auto* details = static_cast<GetDetailsRequest*>(request);
                    Value categoryObj;
                    ModManager_ModsCategoryArray.GetElement(2, &categoryObj);
                    categoryObj.SetMember("loaded", Value(true));
                    if (request->result == Ok) {
                        const BSUserContent& content = details->content;
                        AddModInfoToMap(content);
                        Value newModObj;
                        bool libraryEntry = false;
                        if (!ModManager_ModsDataMap.GetMember(content.GetContentID(), &newModObj)) {
                            ModManager_BlacklistedMods.GetMember(content.GetContentID(), &newModObj);
                            libraryEntry = true;
                        }
                        if (newModObj.IsObject() && content.GetVersion() != details->localVersion) {
                            newModObj.SetMember("localVersion", Value(details->localVersion));
                            newModObj.SetMember("needsUpdate", Value(true));
                            Value entryArray;
                            categoryObj.GetMember("entries", &entryArray);
                            if (!libraryEntry && content.IsDownloadable()) {
                                entryArray.PushBack(newModObj);
                            }
                            BSFilePath strmanifestFilename;
                            strmanifestFilename.SPrintF("%s%s/%s-%d.manifest",
                                BSGameDataSystemUtility::QInstance().GetDataPath(), SettingString(sModsDownloadDirectory),
                                content.GetContentID(), details->localVersion);
                            BSSystemFileStorage manifestFile(strmanifestFilename.c_str(), BSSystemFile::ReadOnly, BSSystemFile::OpenExisting);
                            if (manifestFile.IsGood()) {
                                newModObj.SetMember("downloaded", Value(true));
                                BSScrapArray<BSFixedString> pluginFiles;
                                ModManagerPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
                                for (auto file = pluginFiles.begin(), end = pluginFiles.end(); file != end; ++file) {
                                    TESFile* plugin = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile((*file).QString());
                                    if (plugin && plugin->GetChecked()) {
                                        newModObj.SetMember("installed", Value(true));
                                    }
                                }
                            }
                        }
                        if (newModObj.IsObject()) {
                            Value descVal;
                            UIUtils::CreateManagedString(ModManager_ManagerObj.GetMovie(), &descVal, content.GetDescription());
                            newModObj.SetMember("description", descVal);
                        }
                    } else if (request->result == ReportAccepted || request->result == ReportAlreadySent) {
                        returnToLogin = false;
                    }
                    break;
                }
                case FetchDetails: {
                    if (request->result == Ok) {
                        GetDetailsRequest* details = static_cast<GetDetailsRequest*>(request);
                        const BSUserContent& content = details->content;
                        Value descVal;
                        UIUtils::CreateManagedString(ModManager_ManagerObj.GetMovie(), &descVal, content.GetDescription());
                        dataObj.SetMember("description", descVal);
                        dataObj.SetMember("downloads", Value(static_cast<double>(content.GetDownloads())));
                        dataObj.SetMember("favorites", Value(static_cast<double>(content.GetFavorites())));
                        auto& movie = ModManager_ManagerObj.GetMovie();
                        UIUtils::CreateManagedString(movie, &descVal, content.GetLatestReleaseNote());
                        dataObj.SetMember("releaseNotes", descVal);

                        BSTArray<BSString> requiredModsA(16);
                        content.GetRequiredMods(requiredModsA);
                        Value requiredModNameArray;
                        if (dataObj.GetMember("requiredModNames", &requiredModNameArray) && requiredModNameArray.IsArray()) {
                            requiredModNameArray.RemoveElements(0, -1);
                        } else {
                            ModManager_ManagerObj.GetMovie().CreateArray(&requiredModNameArray);
                        }
                        for (auto mod = requiredModsA.begin(); mod != requiredModsA.end(); ++mod) {
                            Value modId;
                            UIUtils::CreateManagedString(ModManager_ManagerObj.GetMovie(), &modId, (*mod).c_str());
                            Value modDataObj;
                            if (ModManager_ModsDataMap.GetMember(modId.GetString(), &modDataObj)) {
                                Value titleVal;
                                modDataObj.GetMember("text", &titleVal);
                                requiredModNameArray.PushBack(titleVal);
                            } else {
                                GetDependencyRequest* pdlReq = new GetDependencyRequest(FetchDependency,
                                    BSBethesdaPlatform::QInstance()->GetUGCAsync(modId.GetString(), GetUGCCallbackFn), content, modId.GetString());
                                AddAsyncRequest_NoCreate(pdlReq);
                            }
                        }
                        dataObj.SetMember("requiredModNames", requiredModNameArray);

                        BSTArray<BSUserContent::DLC> arRequiredDLC(4);
                        content.GetRequiredDLC(arRequiredDLC);
                        Value requiredDLCArray;
                        if (dataObj.GetMember("requiredDlcIds", &requiredDLCArray) && requiredDLCArray.IsArray()) {
                            requiredDLCArray.RemoveElements(0, -1);
                        } else {
                            ModManager_ManagerObj.GetMovie().CreateArray(&requiredDLCArray);
                        }
                        for (auto dlc = arRequiredDLC.begin(); dlc != arRequiredDLC.end(); ++dlc) {
                            requiredDLCArray.PushBack(Value(static_cast<double>(*dlc)));
                        }
                        dataObj.SetMember("requiredDlcIds", requiredDLCArray);

                        const unsigned count = content.GetDetailedImageCount();
                        if (count) {
                            Value contentIdVal, detailImageArray, detailImageData, detailImageTexName;
                            if (dataObj.GetMember("detailedImages", &detailImageArray) && detailImageArray.IsArray()) {
                                detailImageArray.RemoveElements(0, -1);
                            } else {
                                ModManager_ManagerObj.GetMovie().CreateArray(&detailImageArray);
                            }
                            dataObj.GetMember("contentId", &contentIdVal);
                            for (unsigned i = 0; i < count; ++i) {
                                const unsigned size = static_cast<unsigned>(content.GetDetailedImageSize(i));
                                if (size) {
                                    BSString strdetailImageName;
                                    Scaleform_GFx_Movie_CreateObject(&ModManager_ManagerObj.GetMovie(), &detailImageData, nullptr, nullptr, 0);
                                    strdetailImageName.SPrintF("%s_%u", contentIdVal.GetString(), i);
                                    UIUtils::CreateManagedString(ModManager_ManagerObj.GetMovie(), &detailImageTexName, strdetailImageName.c_str());
                                    detailImageData.SetMember("imageTextureName", detailImageTexName);
                                    detailImageData.SetMember("imageURL", Value(content.GetDetailedImageURL(i)));
                                    detailImageData.SetMember("imageSize", Value(size));
                                    LoadDetailedImage(detailImageData, contentIdVal.GetString());
                                    detailImageArray.PushBack(detailImageData);
                                }
                            }
                            if (!detailImageArray.GetArraySize()) {
                                detailImageArray.SetNull();
                            }
                            dataObj.SetMember("detailedImages", detailImageArray);
                        }
                        ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                    } else if (request->result == ReportAccepted || request->result == ReportAlreadySent) {
                        returnToLogin = false;
                    }
                    break;
                }
                case FetchDependency: {
                    if (request->result == Ok) {
                        auto* dependency = static_cast<GetDependencyRequest*>(request);
                        Value dependentDataObj;
                        ModManager_ModsDataMap.GetMember(dependency->parentContent.GetContentID(), &dependentDataObj);
                        if (!dependentDataObj.IsObject()) {
                            ModManager_BlacklistedMods.GetMember(dependency->parentContent.GetContentID(), &dependentDataObj);
                        }
                        Value titleVal;
                        UIUtils::CreateManagedString(ModManager_ManagerObj.GetMovie(), &titleVal, dependency->content.GetTitle());
                        dataObj.SetMember("text", titleVal);
                        Value requiredModNameArray;
                        if (!dataObj.GetMember("requiredModNames", &requiredModNameArray)) {
                            ModManager_ManagerObj.GetMovie().CreateArray(&requiredModNameArray);
                        }
                        if (requiredModNameArray.IsArray()) {
                            requiredModNameArray.PushBack(titleVal);
                            dependentDataObj.SetMember("requiredModNames", requiredModNameArray);
                            ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dependentDataObj, 1);
                        }
                    } else if (request->result == ReportAccepted || request->result == ReportAlreadySent) {
                        returnToLogin = false;
                    }
                    break;
                }
                case Thumbnail: {
                    if (request->result == Ok) {
                        retryImageAfterError_MainMenu_ModManager = true;
                        DownloadImageRequest* pdlReq = static_cast<DownloadImageRequest*>(request);
                        if (pdlReq->loadState == 0) {
                            ModManager_LoadImageLock.LockForWrite();
                            if (ModManager_PendingImageLoads.Find(pdlReq) == -1) {
                                ModManager_PendingImageLoads.Add(pdlReq);
                            }
                            pdlReq->loadState = 1;
                            removeRequest = false;
                            ModManager_LoadImageLock.UnlockWrite();
                        } else if (pdlReq->loadState == 2 || pdlReq->loadState == 3) {
                            dataObj.SetMember("imageLoadState", Value(pdlReq->loadState == 2 ? 2u : 0u));
                            ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                        }
                    } else if (request->result == ImageError || request->result == ImageUnavailable) {
                        if (retryImageAfterError_MainMenu_ModManager) {
                            retryImageAfterError_MainMenu_ModManager = false;
                            LoadThumbnail(dataObj);
                            ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                        }
                        returnToLogin = false;
                    }
                    break;
                }
                case DetailedImage: {
                    if (request->result == Ok) {
                        retryImageAfterError_MainMenu_ModManager_ModManager_HandleAsyncCallbackResults = true;
                        DownloadImageRequest* pdlReq = static_cast<DownloadImageRequest*>(request);
                        if (pdlReq->loadState == 0) {
                            ModManager_LoadImageLock.LockForWrite();
                            if (ModManager_PendingImageLoads.Find(pdlReq) == -1) {
                                ModManager_PendingImageLoads.Add(pdlReq);
                            }
                            pdlReq->loadState = 1;
                            removeRequest = false;
                            ModManager_LoadImageLock.UnlockWrite();
                        } else if (pdlReq->loadState == 2 || pdlReq->loadState == 3) {
                            Value detailImagesArray, detailImageData;
                            bool allImagesLoaded = true;
                            dataObj.GetMember("detailedImages", &detailImagesArray);
                            const unsigned count = detailImagesArray.GetArraySize();
                            for (unsigned i = 0; i < count; ++i) {
                                Value detailImageTexName;
                                detailImagesArray.GetElement(i, &detailImageData);
                                detailImageData.GetMember("imageTextureName", &detailImageTexName);
                                if (_stricmp(detailImageTexName.GetString(), pdlReq->GetTextureName()) == 0) {
                                    detailImageData.SetMember("imageLoadState", Value(pdlReq->loadState == 2 ? 2u : 0u));
                                }
                                if (detailImageData.GetMember("imageLoadState", &detailImageTexName) && detailImageTexName.GetUInt() != 2) {
                                    allImagesLoaded = false;
                                }
                            }
                            if (allImagesLoaded) {
                                ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                            }
                        }
                    } else if (request->result == ImageError || request->result == ImageUnavailable) {
                        if (retryImageAfterError_MainMenu_ModManager_ModManager_HandleAsyncCallbackResults) {
                            retryImageAfterError_MainMenu_ModManager_ModManager_HandleAsyncCallbackResults = false;
                            Value detailImagesArray, detailImageData;
                            dataObj.GetMember("detailedImages", &detailImagesArray);
                            const unsigned count = detailImagesArray.GetArraySize();
                            for (unsigned i = 0; i < count; ++i) {
                                Value detailImageTexName;
                                detailImagesArray.GetElement(i, &detailImageData);
                                detailImageData.GetMember("imageTextureName", &detailImageTexName);
                                if (_stricmp(detailImageTexName.GetString(), static_cast<DownloadImageRequest*>(request)->GetTextureName()) == 0) {
                                    LoadDetailedImage(detailImageData, request->contentId);
                                }
                            }
                            ModManager_ManagerObj.Invoke("onDataObjectChange", nullptr, &dataObj, 1);
                        }
                        returnToLogin = false;
                    }
                    break;
                }
                case FetchLegalDocument: {
                    if (request->result == Ok) {
                        bool accepted = true;
                        for (unsigned i = 0; i < ModManager_LegalDocsA.GetSize(); ++i) {
                            if (static_cast<GetIntRequest*>(request)->value == ModManager_LegalDocsA[i].id) {
                                ModManager_DocsAcceptedA[i] = true;
                            }
                        }
                        for (unsigned i = 0; i < ModManager_DocsAcceptedA.GetSize() && accepted; ++i) {
                            accepted = ModManager_DocsAcceptedA[i];
                        }
                        if (accepted) {
                            const char* strAuthID;
                            uint64_t AuthIDSize;
                            BSSystemUtility::QInstance().GetAuthID(strAuthID, AuthIDSize);
                            if (strAuthID && *strAuthID) {
                                if (ModManager_bDoUnamePassLoginAfterEula) {
                                    AttemptLogin(OptionalString(ModManager_strLastUsername), OptionalString(ModManager_strLastPassword), false);
                                } else {
                                    DoLinkedLogin();
                                }
                            } else {
                                ShowSpinnerText("$Waiting for data...");
                                ModManager_QueuedActions |= 2;
                            }
                        }
                    } else {
                        ReturnToLoginAfterFailure(request->result, FetchLegalDocument);
                    }
                    break;
                }
                case FetchBlacklist:
                    returnToLogin = false;
                    break;
                case FetchEmail:
                    if (request->result == Ok) {
                        PopulateEmail(OptionalString(static_cast<StringStringRequest*>(request)->first));
                    }
                    break;
                default:
                    break;
                }
            }
        } else {
            removeRequest = true;
        }

        if (returnToLogin && request->type == FetchDependency && request->result == InProgress) {
            removeRequest = true;
        }
        if (returnToLogin && request->type != FetchDependency && request->result != Ok && request->result != InProgress) {
            ReturnToLoginAfterFailure(request->result, request->type);
            it = ModManager_AsyncRequestLog.end();
        } else if (removeRequest) {
            delete request;
            it = ModManager_AsyncRequestLog.RemoveAt(it);
        } else {
            ++it;
        }
    }
    ModManager_NumEffectiveDownloadsG = pendingDownloads;
    for (auto it = ModManager_PendingRequests.begin(), end = ModManager_PendingRequests.end(); it != end; ++it) {
        ModManager_AsyncRequestLog.Add(*it);
    }
    ModManager_PendingRequests.Clear();

    if (ModManager_ModDataInitState == 1 && !WaitingOnAsyncTask(FetchSubscribed) && !WaitingOnAsyncTask(SearchCategory)
            && !WaitingOnAsyncTask(FetchBlacklist)) {
        PopulateLibraryPluginList();
        Value minimalModeVal;
        ModManager_ManagerObj.GetMember("minimalMode", &minimalModeVal);
        if (!minimalModeVal.GetBool()) {
            UninstallBlacklistedMods();
        }
        ModManager_ManagerObj.Invoke("onInitDataComplete", nullptr, &ModManager_LibraryPluginArray, 1);
        ModManager_ModDataInitState = 2;
    }
    ModManager_AsyncLogLock.UnlockWrite();
}
}   // namespace ns_ModManager_HandleAsyncCallbackResults
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
