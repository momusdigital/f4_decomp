// Functions of game/interface/menus/CreationClubMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <functional>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include <math.h>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "enums/BSPlatform.h"
#include "enums/CreationClub.h"

// @f4 0x140b51f70  game/interface/menus/CreationClubMenu.cpp:2150
namespace ns_CreationClub_HandleAsyncRequests {
namespace Scaleform {
namespace GFx {
class Value;
class Movie {
public:
    void CreateArray(Value* pvalue);
};
class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };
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
        VT_DisplayObject = 0x0A,
        VT_Closure = 0x0B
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
    class ObjectInterface {
    public:
        void* vftable;
        Movie* pMovieRoot;

        void ObjectRelease(Value* pval, void* pdata);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        uint32_t GetArraySize(void* pdata) const;
        bool GetElement(void* pdata, uint32_t idx, Value* pval) const;
        bool PushBack(void* pdata, const Value& value);
        bool RemoveElements(void* pdata, uint32_t idx, int32_t count);
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux) {}
    // Q14: returns a copy of a temporary value: the login argument is built as a temporary and copied, as in the original
    static Value Make(const Value& v) { return v; }

    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    const Value& operator=(const Value& src);

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const { return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject || GetType() == VT_Closure; }

    bool GetBool() const { return mValue.BValue; }
    int32_t GetInt() const { return mValue.IValue; }
    uint32_t GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, size_t nargs = 0) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    uint32_t GetArraySize() const {
        return pObjectInterface->GetArraySize(mValue.pData);
    }
    bool GetElement(uint32_t idx, Value* pval) const {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }
    bool PushBack(const Value& val) {
        return pObjectInterface->PushBack(mValue.pData, val);
    }
    bool RemoveElements(uint32_t idx, int32_t count = -1) {
        return pObjectInterface->RemoveElements(mValue.pData, idx, count);
    }
};
}
}

void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* pvalue, const char* className, const Scaleform::GFx::Value* pargs, unsigned nargs);



template <>
class BSStringT<char, -1, DynamicMemoryManagementPol> {
public:
    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStringT() : pData(0), sLen(0), sMaxLen(0) {}
    BSStringT(const char* apString) : pData(0), sLen(0), sMaxLen(0) {
        Set(apString, 0);
    }
    ~BSStringT() {
        char* p = pData;
        if (p) {
            MemoryManager::Instance().Deallocate(p, false);
            pData = 0;
        }
    }
    bool Set(const char* apString, size_t auiSize = 0);
    // Q14: template member body visible in this unit (matches BSString.h); lets the compiler prove `this` does not escape
    int SPrintF(const char* apFormat, ...) {
        va_list args;
        va_start(args, apFormat);
        char buf[4096];
        int len = _vsnprintf_s(buf, sizeof(buf), _TRUNCATE, apFormat, args);
        va_end(args);
        if (len > 0) {
            if (pData && sMaxLen <= len) {
                MemoryManager::Instance().Deallocate(pData, false);
                pData = 0;
            }
            if (!pData) {
                pData = static_cast<char*>(MemoryManager::Instance().Allocate(len + 1, 0, false));
                sMaxLen = static_cast<uint16_t>(len + 1);
            }
            memcpy(pData, buf, len + 1);
            sLen = static_cast<uint16_t>(len);
        }
        return len;
    }
    const char* c_str() const { return pData ? pData : ""; }
    bool operator==(const char* apStr) const {
        const char* lhs = c_str();
        if (apStr) {
            if (_stricmp(lhs, apStr) == 0) return true;
            return false;
        }
        if (!pData) return true;
        return false;
    }
};

template <>
class BSStringT<char, 260, FixedLengthMemoryManagementPol> {
public:
    char buffer[260];
    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStringT() : pData(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pData = 0; }
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pData ? pData : ""; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
typedef BSStringT<char, 260, FixedLengthMemoryManagementPol> BSString260;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aVal);
    T& operator[](uint32_t aIdx) { return static_cast<T*>(data)[aIdx]; }
    const T& operator[](uint32_t aIdx) const { return data[aIdx]; }
};

template <class T>
class BSScrapArray {
public:
    void* pHeap;
    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;

    ~BSScrapArray();
    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator(const iterator& o) : ptr(o.ptr) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
    };
    iterator begin() { return iterator(kBase.size == 0 ? 0 : static_cast<T*>(kAllocator.data)); }
    iterator end() { return iterator(kBase.size == 0 ? 0 : static_cast<T*>(kAllocator.data) + kBase.size); }
};

class BSSystemFileStorage {
public:
    uint32_t uiFlags;
    uint64_t uiPos;
    bool bSwapped;
    struct {
        uint32_t uiFlags;
        void* hFile;
    } kFile;
    bool bRead;
    bool bWrite;
    bool bValid;

    BSSystemFileStorage(const char* apFilename, uint32_t auiMode, uint32_t auiShare);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
};

class BSSystemUtility {
public:
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    virtual void GetAuthID(const char** appAuthID, const char** appSize);
};

class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    char pad[0x44c];
    char cDataDir[1];
};

class TESFile {
public:
    bool GetChecked() const;
};

class TESDataHandler {
public:
    TESFile* GetListFile(const char* apName);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString);
}

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

namespace BSPlatform {
enum BNetResult {
    BNET_OK = 0
};

class BSCreation {
public:
    bool bOwned;
    bool bPurchased;
    bool bBundled;
    BSString strTitle;
    BSString strDescription;
    BSString strAuthor;
    BSString strSummary;
    BSString strDisplayName;
    uint64_t uiTimestamp;
    BSTArray<BSString, BSTArrayHeapAllocator> kGallery;
    uint32_t uiCategory;
    BSTArray<BSString, BSTArrayHeapAllocator> kDownloads;
    BSString strContentID;
    uint64_t uiFileSize;
    BSString strThumbnail;
    uint16_t usSettings;
    BSString strPlatform;
    uint64_t uiRequestID;
    int32_t iVersion;
    uint64_t uiDownloadSize;
    bool bAvailable;
    uint32_t uiState;
    uint64_t uiInstalledSize;
    uint64_t uiUpdatedAt;

    BSCreation();
    BSCreation(const BSCreation& arOther);
    ~BSCreation();
    BSCreation& operator=(const BSCreation& arOther);
    const char* GetDetailedImageURL(uint32_t auiIndex) const;
    uint64_t GetDetailedImageSize(uint32_t auiIndex) const;
    bool IsDownloadable() const;
};

class BSSearchParams {
public:
    uint32_t uiPage;
    uint32_t uiPageSize;
    uint32_t uiCategory;
    BSString strFilter;
    BSString strSort;
    BSTArray<BSString, BSTArrayHeapAllocator> kTags;

    BSSearchParams() : uiPage(1), uiPageSize(500), uiCategory(0) {
        BSTArrayHeapAllocator_ctor(&kTags);
        BSTArrayBase_ctor(&kTags);
    }
    ~BSSearchParams();
};

class BSBethesdaPlatform {
public:
    bool IsLoggedIn(bool abCheck) const;
    BNetResult GetCreation(const char* apContentID, BSCreation& arOut);
    uint64_t GetCreationAsync(const char* apContentID, std::function<void(BNetResult, uint64_t, const BSCreation&)> aCallback);
    uint64_t GetWalletBalanceAsync(std::function<void(BNetResult, uint64_t, int32_t)> aCallback);
    uint64_t GetPurchasedCreationsListAsync(const BSSearchParams& arParams, std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);
    uint64_t GetBundleChildCreationsAsync(const char* apContentID, std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);
};
}

const char* BSPlatform_BSBethesdaPlatform_GetBNetResultString(BSPlatform::BNetResult aResult);
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

namespace CreationClubPluginUtility {
void GetPluginFilesFromManifest(const BSSystemFileStorage& arFile, BSScrapArray<BSFixedString>& arOut);
}

namespace CreationClub {
enum ASYNC_REQUEST_TYPE : uint32_t {
    ASYNC_REQ_NONE = 0,
    ASYNC_REQ_MAX = 0xFFFFFFFFU
};

struct AsyncModRequest {
    virtual ~AsyncModRequest();
    uint64_t _ID;
    ASYNC_REQUEST_TYPE _Type;
    BSPlatform::BNetResult _Result;
    const char* _AffectedContentID;

    AsyncModRequest(uint64_t aID, ASYNC_REQUEST_TYPE aType)
        : _ID(aID), _Type(aType), _Result(BSPlatform::BNetResult(325)), _AffectedContentID(0) {}
};

struct GetCreationRequest : public AsyncModRequest {
    BSString _Name;
    BSPlatform::BSCreation _Creation;
    int32_t _LocalVersion;
    virtual ~GetCreationRequest();
    GetCreationRequest(uint64_t aID) : AsyncModRequest(aID, ASYNC_REQUEST_TYPE(11)) {}
};

struct GetIntRequest : public AsyncModRequest {
    int32_t _Value;
    virtual ~GetIntRequest();
    GetIntRequest(uint64_t aID) : AsyncModRequest(aID, ASYNC_REQUEST_TYPE(8)) {}
};

struct CategorySearchRequest : public AsyncModRequest {
    BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _Creations;
    uint32_t _Category;
    CategorySearchRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* apContentID);
};

struct BundleChildrenRequest : public AsyncModRequest {
    BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _Children;
    BSPlatform::BSCreation _Bundle;
    BundleChildrenRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* apContentID);
};

struct DownloadImageRequest : public AsyncModRequest {
    BSString _ImageName;
    uint32_t _Unknown1;
    uint32_t _Unknown2;
    uint32_t _Unknown3;
    uint32_t _ImageState;
};

struct EulaRequest : public AsyncModRequest {
    uint32_t _EulaID;
};

struct StringRequest : public AsyncModRequest {
    BSString _Str;
};

struct PurchaseRequest : public AsyncModRequest {
    uint64_t _Req;
    uint64_t _Entry;
    BSPlatform::BSCreation _Creation;
};

struct NewAccountRequest : public AsyncModRequest {
    Scaleform::GFx::Value _Value;
};

void BnetInt32CallbackFn(BSPlatform::BNetResult, uint64_t, int32_t);
void BnetCreationCallbackFn(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&);
void BnetCreationListCallbackFn(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&);

void LinkAccount();
void onLoginSuccess();
void PopulateEULA(bool abFlag);
void PopulateEmail(const char* apEmail);
void DoLinkedLogin();
void EnterEulaScreen();
void UpdateCreationCredits(int32_t aiCredits);
void AddDataEntries(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>& arCreations, Scaleform::GFx::Value& arEntries);
void AddCreationInfoToMap(const BSPlatform::BSCreation& arCreation);
void AddAsyncRequest_NoCreate(AsyncModRequest* apRequest);
// Q14: mirrors CreationClub::AddAsyncRequest in CreationClubMenu.cpp so GetCreationRequest inlines naturally
static AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* apContentID = 0) {
    AsyncModRequest* req = 0;
    if (aType == 11) {
        req = new GetCreationRequest(aID);
    } else if (aType == 9) {
        req = new CategorySearchRequest(aType, aID, apContentID);
    } else if (aType == 8) {
        req = new GetIntRequest(aID);
    } else if (aType == 13) {
        req = new BundleChildrenRequest(aType, aID, apContentID);
    }
    AddAsyncRequest_NoCreate(req);
    return req;
}

void QueueCreationDownload(Scaleform::GFx::Value& arItem);
void QueueBundleDownload(Scaleform::GFx::Value& arItem);
void LoadThumbnail(Scaleform::GFx::Value& arItem);
void LoadGalleryImage(Scaleform::GFx::Value& arImage, const char* apContentID);
bool AttemptLogin(const char* apUser, const char* apPass, bool abFlag);
void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType);

void HandleAsyncRequests(AsyncModRequest* apRequest, Scaleform::GFx::Value& arDataObj, bool& arShouldRemoveRequest, bool& arShouldShowError);
}

extern Scaleform::GFx::Value CreationClub_ManagerObj;
extern Scaleform::GFx::Value CreationClub_LoginObj;
extern Scaleform::GFx::Value CreationClub_CreationCategoryArray;
extern Scaleform::GFx::Value CreationClub_CreationDataMap;
extern bool CreationClub_bIsAccountLinked;
extern bool CreationClub_bNeedEula;
extern bool CreationClub_bLoginNeedsLink;
extern bool CreationClub_bAutoAcceptEula;
extern bool CreationClub_bDoUnamePassLoginAfterEula;
extern uint32_t CreationClub_QueuedActions;
extern int32_t CreationClub_Credits;
extern const char* sBNetDeveloperEmail_uValue_str;
extern const char* sBNetDeveloperUsername_uValue_str;
extern BSString CreationClub_strCurrentCreationId;
extern BSPlatform::BSCreation CreationClub_CurrentCreation;
extern uint32_t CreationClub_DefaultSortOrder;
extern int32_t CreationClub_DefaultNumResults;
extern const char* sCreationsDownloadDirectory_uValue_str;
// Q14: 64-byte EULA record; only the id at offset 0 is read here, the rest is unnamed
struct EulaEntry {
    uint32_t uiEulaID;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
extern BSTArray<EulaEntry, BSTArrayHeapAllocator> CreationClub_LegalDocsA;
extern BSTArray<bool, BSTArrayHeapAllocator> CreationClub_DocsAcceptedA;
extern const char* CreationClub_strLastUsername;
extern const char* CreationClub_strLastPassword;
extern BSReadWriteLock CreationClub_LoadImageLock;
extern BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator> CreationClub_PendingImageLoads;
// Q14: unit-local flags of the menu source file (the second is retryImageAfterError in the debug info); internal
// linkage lets the image-state load move above their stores as in the original
static bool CreationClub_HandleAsyncRequests_data = true;
static bool retryImageAfterError_CreationClubMenu = true;

// src: PC_PDB_2019 0x140b51f70
void CreationClub::HandleAsyncRequests(AsyncModRequest* apRequest, Scaleform::GFx::Value& arDataObj, bool& arShouldRemoveRequest, bool& arShouldShowError) {
    switch (apRequest->_Type) {
    case ::CreationClub::ART_DEV_LOGIN:
    case ::CreationClub::ART_STANDARD_LOGIN:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            if (!CreationClub_bIsAccountLinked && CreationClub_bLoginNeedsLink) {
                LinkAccount();
            }
            onLoginSuccess();
        } else if (apRequest->_Result == ::BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT) {
            CreationClub_bDoUnamePassLoginAfterEula = true;
            CreationClub_bAutoAcceptEula = false;
            PopulateEULA(false);
            arShouldShowError = false;
        }
        break;
    case ::CreationClub::ART_LINKED_LOGIN:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            CreationClub_bIsAccountLinked = true;
            onLoginSuccess();
        } else if (apRequest->_Result == ::BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT) {
            CreationClub_bAutoAcceptEula = false;
            CreationClub_bDoUnamePassLoginAfterEula = false;
            PopulateEULA(false);
            arShouldShowError = false;
        } else if (apRequest->_Result == ::BSPlatform::BNET_ACCOUNT_NOT_LINKED || apRequest->_Result == ::BSPlatform::BNET_EXTERNAL_AUTHENTICATION_ERROR) {
            CreationClub_bAutoAcceptEula = true;
            CreationClub_bIsAccountLinked = false;
            PopulateEmail(sBNetDeveloperEmail_uValue_str);
            arShouldShowError = false;
        }
        break;
    case ::CreationClub::ART_LINK_1ST_PARTY_TO_BNET:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            CreationClub_bIsAccountLinked = true;
            if (CreationClub_bNeedEula) {
                PopulateEULA(false);
            } else if (CreationClub_bAutoAcceptEula) {
                DoLinkedLogin();
            }
        } else if ((apRequest->_Result == ::BSPlatform::BNET_ACCOUNT_NOT_LINKED || apRequest->_Result == ::BSPlatform::BNET_EXTERNAL_AUTHENTICATION_ERROR) && BSTSingletonSDMBase_pinstanceS_BSPlatform->IsLoggedIn(true)) {
            arShouldShowError = false;
            onLoginSuccess();
        }
        break;
    case ::CreationClub::ART_GET_LEGAL_DOCS:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            PopulateEULA(true);
        }
        break;
    case ::CreationClub::ART_CREATE_QUICK_ACCT:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            LinkAccount();
        } else if (apRequest->_Result == ::BSPlatform::BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN) {
            CreationClub_bAutoAcceptEula = false;
            arShouldShowError = false;
            CreationClub_LoginObj.Invoke("HideSpinner");
            Scaleform::GFx::Value arg = Scaleform::GFx::Value::Make(sBNetDeveloperUsername_uValue_str);
            CreationClub_LoginObj.Invoke("ShowLoginScreen", 0, &arg, 1);
        } else if (apRequest->_Result == ::BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT) {
            CreationClub_bNeedEula = true;
            arShouldShowError = false;
            LinkAccount();
            EnterEulaScreen();
        } else {
            CreationClub_LoginObj.Invoke("HideSpinner");
            Scaleform::GFx::Value args[2];
            args[0] = static_cast<NewAccountRequest*>(apRequest)->_Value;
            args[1] = Scaleform::GFx::Value(BSPlatform_BSBethesdaPlatform_GetBNetResultString(apRequest->_Result));
            CreationClub_LoginObj.Invoke("ShowNewAccountPage", 0, args, 2);
        }
        break;
    case ::CreationClub::ART_GET_CREATION_CATEGORIES:
        CreationClub_QueuedActions |= 2;
        break;
    case ::CreationClub::ART_UPDATE_WALLET:
        UpdateCreationCredits(static_cast<GetIntRequest*>(apRequest)->_Value);
        break;
    case ::CreationClub::ART_CLOSE_CREDIT_SCREEN: {
        UpdateCreationCredits(static_cast<GetIntRequest*>(apRequest)->_Value);
        Scaleform::GFx::Value credits(CreationClub_Credits);
        CreationClub_ManagerObj.Invoke("OnExitCreditScreen", 0, &credits, 1);
        break;
    }
    case ::CreationClub::ART_CATEGORY_REFRESH:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            CategorySearchRequest* req = static_cast<CategorySearchRequest*>(apRequest);
            BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>& creations = req->_Creations;
            uint32_t category = req->_Category;
            Scaleform::GFx::Value categoryObj, entryArray, tempCategory, isLoadedVal;
            for (uint32_t i = 0; i < CreationClub_CreationCategoryArray.GetArraySize(); ++i) {
                Scaleform::GFx::Value categoryVal;
                CreationClub_CreationCategoryArray.GetElement(i, &categoryObj);
                categoryObj.GetMember("category", &categoryVal);
                if (static_cast<uint32_t>(categoryVal.GetInt()) == category) {
                    break;
                }
            }
            categoryObj.GetMember("loaded", &isLoadedVal);
            categoryObj.GetMember("entries", &entryArray);
            bool notify = entryArray.GetArraySize() != 0 || (isLoadedVal.GetType() == Scaleform::GFx::Value::VT_Boolean && isLoadedVal.GetBool());
            entryArray.RemoveElements(0, -1);
            AddDataEntries(creations, entryArray);
            categoryObj.SetMember("loaded", Scaleform::GFx::Value(true));
            if (notify) {
                Scaleform::GFx::Value arg(static_cast<double>(req->_Category));
                CreationClub_ManagerObj.Invoke("onDataCategoryUpdate", 0, &arg, 1);
            }
        }
        break;
    case ::CreationClub::ART_PURCHASE_MOD:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            GetCreationRequest* req = static_cast<GetCreationRequest*>(apRequest);
            uint64_t id = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetCreationAsync(req->_Name.c_str(), &BnetCreationCallbackFn);
            if (id != ~uint64_t(0)) {
                GetCreationRequest* newReq = static_cast<GetCreationRequest*>(AddAsyncRequest(ASYNC_REQUEST_TYPE(11), id, 0));
                if (newReq) {
                    newReq->_Name.Set(CreationClub_strCurrentCreationId.c_str(), 0);
                }
            }
            BSPlatform::BSSearchParams params;
            params.uiCategory = CreationClub_DefaultSortOrder;
            params.uiPageSize = CreationClub_DefaultNumResults > 0 ? CreationClub_DefaultNumResults : 1;
            id = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetPurchasedCreationsListAsync(params, &BnetCreationListCallbackFn);
            if (id != ~uint64_t(0)) {
                CategorySearchRequest* listReq = static_cast<CategorySearchRequest*>(AddAsyncRequest(ASYNC_REQUEST_TYPE(9), id, 0));
                if (listReq) {
                    listReq->_Category = 2;
                }
            }
            id = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetWalletBalanceAsync(&BnetInt32CallbackFn);
            if (id != ~uint64_t(0)) {
                AddAsyncRequest(ASYNC_REQUEST_TYPE(8), id, 0);
            }
            Scaleform::GFx::Value CurrModObj;
            CreationClub_CreationDataMap.GetMember(req->_Name.c_str(), &CurrModObj);
            if (!req->_Creation.bBundled) {
                QueueCreationDownload(CurrModObj);
            } else {
                QueueBundleDownload(CurrModObj);
            }
        } else if (apRequest->_Result == ::BSPlatform::BNET_MTX_ITEM_ALREADY_FULFILLED_AND_ACTIVE) {
            arShouldShowError = false;
            CreationClub_ManagerObj.Invoke("OnModPurchase");
        }
        break;
    case ::CreationClub::ART_UPDATE_MOD_AFTER_PURCHASE:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            PurchaseRequest* req = static_cast<PurchaseRequest*>(apRequest);
            req->_Creation.bPurchased = true;
            AddCreationInfoToMap(req->_Creation);
            CreationClub_ManagerObj.Invoke("OnModPurchase");
        } else {
            BSString pBnetResultString(BSPlatform_BSBethesdaPlatform_GetBNetResultString(apRequest->_Result));
            CreationClub_ManagerObj.Invoke("OnModPurchase");
        }
        break;
    case ::CreationClub::ART_GET_CREATION:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            GetCreationRequest* req = static_cast<GetCreationRequest*>(apRequest);
            BSPlatform::BSCreation creation(req->_Creation);
            AddCreationInfoToMap(creation);
            if (CreationClub_strCurrentCreationId == creation.strContentID.c_str()) {
                CreationClub_CurrentCreation = creation;
            }
            Scaleform::GFx::Value newModObj, newValue, newArray, contentId;
            if (CreationClub_CreationDataMap.GetMember(creation.strContentID.c_str(), &newModObj)) {
                newModObj.GetMember("contentId", &contentId);
                UIUtils::CreateManagedString(*CreationClub_ManagerObj.pObjectInterface->pMovieRoot, &newValue, creation.strDescription.c_str());
                newModObj.SetMember("description", newValue);
                CreationClub_ManagerObj.pObjectInterface->pMovieRoot->CreateArray(&newArray);
                newModObj.SetMember("gallery", newArray);
                for (uint32_t i = 0; i < creation.kGallery.size; ++i) {
                    Scaleform::GFx::Value arrayChild;
                    BSString strdetailImageName;
                    Scaleform_GFx_Movie_CreateObject(CreationClub_ManagerObj.pObjectInterface->pMovieRoot, &arrayChild, 0, 0, 0);
                    newArray.PushBack(arrayChild);
                    strdetailImageName.SPrintF("%s_%u", req->_Name.c_str(), i);
                    UIUtils::CreateManagedString(*CreationClub_ManagerObj.pObjectInterface->pMovieRoot, &newValue, strdetailImageName.c_str());
                    arrayChild.SetMember("imageLoadState", Scaleform::GFx::Value(0.0));
                    arrayChild.SetMember("imageTextureName", newValue);
                    arrayChild.SetMember("imageURL", Scaleform::GFx::Value(creation.GetDetailedImageURL(i)));
                    arrayChild.SetMember("imageSize", Scaleform::GFx::Value(static_cast<double>(creation.GetDetailedImageSize(i))));
                    LoadGalleryImage(arrayChild, contentId.GetString());
                }
            }
            if (creation.bBundled) {
                uint64_t requestId = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetBundleChildCreationsAsync(creation.strThumbnail.c_str(), &BnetCreationListCallbackFn);
                if (requestId != ~uint64_t(0)) {
                    BundleChildrenRequest* bundleReq = static_cast<BundleChildrenRequest*>(AddAsyncRequest(ASYNC_REQUEST_TYPE(13), requestId, 0));
                    if (bundleReq) {
                        bundleReq->_Bundle = creation;
                    }
                }
            } else {
                CreationClub_ManagerObj.SetMember("HaveCreationDetails", Scaleform::GFx::Value(true));
            }
            CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &arDataObj, 1);
        }
        break;
    case ::CreationClub::ART_GET_BUNDLE_CHILDREN:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            BundleChildrenRequest* req = static_cast<BundleChildrenRequest*>(apRequest);
            Scaleform::GFx::Value arrayChild, bundleObj, newArray, tempVal;
            CreationClub_CreationDataMap.GetMember(req->_Bundle.strContentID.c_str(), &bundleObj);
            CreationClub_ManagerObj.pObjectInterface->pMovieRoot->CreateArray(&newArray);
            bundleObj.SetMember("bundleIDs", newArray);
            bundleObj.SetMember("numBundleDownloads", Scaleform::GFx::Value(req->_Children.size));
            bool bcOwned = true, bcDownloaded = true, bcInstalled = true;
            for (uint32_t i = 0; i < req->_Children.size; ++i) {
                newArray.PushBack(Scaleform::GFx::Value(req->_Children[i].strContentID.c_str()));
                if (CreationClub_CreationDataMap.GetMember(req->_Children[i].strContentID.c_str(), &arrayChild)) {
                    if (!arrayChild.GetMember("owned", &tempVal) || !tempVal.GetBool()) bcOwned = false;
                    if (!arrayChild.GetMember("downloaded", &tempVal) || !tempVal.GetBool()) bcDownloaded = false;
                    if (!arrayChild.GetMember("installed", &tempVal) || !tempVal.GetBool()) bcInstalled = false;
                } else {
                    bcOwned = false;
                    bcDownloaded = false;
                    BSPlatform::BSCreation out;
                    BSTSingletonSDMBase_pinstanceS_BSPlatform->GetCreation(req->_Children[i].strContentID.c_str(), out);
                    AddCreationInfoToMap(out);
                }
            }
            if (bcOwned) bundleObj.SetMember("owned", Scaleform::GFx::Value(true));
            if (bcDownloaded) bundleObj.SetMember("downloaded", Scaleform::GFx::Value(true));
            if (bcInstalled) bundleObj.SetMember("installed", Scaleform::GFx::Value(true));
            CreationClub_ManagerObj.SetMember("HaveCreationDetails", Scaleform::GFx::Value(true));
            CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &arDataObj, 1);
        }
        break;
    case ::CreationClub::ART_DOWNLOAD_THUMBNAIL:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            CreationClub_HandleAsyncRequests_data = true;
            {
                DownloadImageRequest* pdlReq = static_cast<DownloadImageRequest*>(apRequest);
                if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 0) {
                    CreationClub_LoadImageLock.LockForWrite();
                    int32_t found = -1;
                    uint32_t count = CreationClub_PendingImageLoads.size;
                    uint32_t i = 0;
                    if (count > 0) {
                        DownloadImageRequest** p = static_cast<DownloadImageRequest**>(CreationClub_PendingImageLoads.data);
                        do {
                            if (found != -1) break;
                            if (*p == apRequest) found = i;
                            ++i;
                            ++p;
                        } while (i < count);
                    }
                    if (found == -1) CreationClub_PendingImageLoads.Add(pdlReq);
                    static_cast<DownloadImageRequest*>(apRequest)->_ImageState = 1;
                    arShouldRemoveRequest = false;
                    CreationClub_LoadImageLock.UnlockWrite();
                    break;
                }
            }
            if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 || static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 3) {
                arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(static_cast<double>(static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 ? 2U : 0U)));
                CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &arDataObj, 1);
            }
        } else if (apRequest->_Result == ::BSPlatform::BNET_UNKNOWN_ERROR || apRequest->_Result == ::BSPlatform::BNET_FILE_ERROR) {
            if (CreationClub_HandleAsyncRequests_data) {
                CreationClub_HandleAsyncRequests_data = false;
                LoadThumbnail(arDataObj);
                CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &arDataObj, 1);
            }
            arShouldShowError = false;
        }
        break;
    case ::CreationClub::ART_DOWNLOAD_DETAILED_IMAGE:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            retryImageAfterError_CreationClubMenu = true;
            {
                DownloadImageRequest* pdlReq = static_cast<DownloadImageRequest*>(apRequest);
                if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 0) {
                    CreationClub_LoadImageLock.LockForWrite();
                    int32_t found = -1;
                    uint32_t count = CreationClub_PendingImageLoads.size;
                    uint32_t i = 0;
                    if (count > 0) {
                        DownloadImageRequest** p = static_cast<DownloadImageRequest**>(CreationClub_PendingImageLoads.data);
                        do {
                            if (found != -1) break;
                            if (*p == apRequest) found = i;
                            ++i;
                            ++p;
                        } while (i < count);
                    }
                    if (found == -1) CreationClub_PendingImageLoads.Add(pdlReq);
                    static_cast<DownloadImageRequest*>(apRequest)->_ImageState = 1;
                    arShouldRemoveRequest = false;
                    CreationClub_LoadImageLock.UnlockWrite();
                    break;
                }
            }
            if (static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 || static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 3) {
                Scaleform::GFx::Value detailImagesArray, detailImagesData;
                // Q14: flag set before the gallery lookup (decides the saved-register seats)
                bool ready = true;
                arDataObj.GetMember("gallery", &detailImagesArray);
                uint32_t count = detailImagesArray.GetArraySize();
                for (uint32_t i = 0; i < count; ++i) {
                    Scaleform::GFx::Value tempVal;
                    detailImagesArray.GetElement(i, &detailImagesData);
                    detailImagesData.GetMember("imageTextureName", &tempVal);
                    if (!_stricmp(tempVal.GetString(), static_cast<DownloadImageRequest*>(apRequest)->_ImageName.c_str())) {
                        detailImagesData.SetMember("imageLoadState", Scaleform::GFx::Value(static_cast<double>(static_cast<DownloadImageRequest*>(apRequest)->_ImageState == 2 ? 2U : 0U)));
                    }
                    if (detailImagesData.GetMember("imageLoadState", &tempVal) && tempVal.GetNumber() != 2.0) {
                        ready = false;
                    } else if (ready) {
                        CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &arDataObj, 1);
                    }
                }
            }
        } else if (apRequest->_Result == ::BSPlatform::BNET_UNKNOWN_ERROR || apRequest->_Result == ::BSPlatform::BNET_FILE_ERROR) {
            arShouldShowError = false;
            if (retryImageAfterError_CreationClubMenu) {
                retryImageAfterError_CreationClubMenu = false;
                DownloadImageRequest* pdlReq2 = static_cast<DownloadImageRequest*>(apRequest);
                Scaleform::GFx::Value detailImagesArray, detailImagesData;
                arDataObj.GetMember("detailedImages", &detailImagesArray);
                if (detailImagesArray.IsArray()) {
                    uint32_t count = detailImagesArray.GetArraySize();
                    for (uint32_t i = 0; i < count; ++i) {
                        Scaleform::GFx::Value tempVal;
                        detailImagesArray.GetElement(i, &detailImagesData);
                        detailImagesData.GetMember("imageTextureName", &tempVal);
                        if (!_stricmp(tempVal.GetString(), pdlReq2->_ImageName.c_str())) {
                            LoadGalleryImage(detailImagesData, apRequest->_AffectedContentID);
                        }
                    }
                }
                CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &arDataObj, 1);
            }
        }
        break;
    case ::CreationClub::ART_ACCEPT_LEGAL_DOC:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            EulaRequest* req = static_cast<EulaRequest*>(apRequest);
            bool allAccepted = true;
            for (uint32_t i = 0; i < CreationClub_LegalDocsA.size; ++i) {
                if (req->_EulaID == CreationClub_LegalDocsA[i].uiEulaID) {
                    CreationClub_DocsAcceptedA[i] = true;
                }
            }
            if (CreationClub_DocsAcceptedA.size > 0) {
                uint32_t i = 0;
                do {
                    if (!allAccepted) break;
                    allAccepted = static_cast<bool*>(CreationClub_DocsAcceptedA.data)[i];
                    ++i;
                } while (i < CreationClub_DocsAcceptedA.size);
            }
            if (allAccepted) {
                const char* strAuthID;
                const char* AuthIDSize;
                BSSystemUtility::QInstance().GetAuthID(&strAuthID, &AuthIDSize);
                if (!strAuthID || !*strAuthID) {
                    onLoginSuccess();
                } else if (!CreationClub_bDoUnamePassLoginAfterEula) {
                    DoLinkedLogin();
                } else {
                    AttemptLogin(CreationClub_strLastUsername ? CreationClub_strLastUsername : "", CreationClub_strLastPassword ? CreationClub_strLastPassword : "", false);
                }
            }
        } else {
            ReturnToLoginAfterFailure(apRequest->_Result, ASYNC_REQUEST_TYPE(16));
        }
        break;
    case ::CreationClub::ART_GET_EMAIL:
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            PopulateEmail(static_cast<StringRequest*>(apRequest)->_Str.c_str());
        } else if (apRequest->_Result == ::BSPlatform::BNET_EXTERNAL_AUTHENTICATION_ERROR) {
            arShouldShowError = false;
            PopulateEmail("");
        }
        break;
    case ::CreationClub::ART_DOWNLOAD_CREATION:
        break;
    case ::CreationClub::ART_GET_DOWNLOADED_CREATION_INFO: {
        Scaleform::GFx::Value tempCategory;
        CreationClub_CreationCategoryArray.GetElement(1, &tempCategory);
        tempCategory.SetMember("loaded", Scaleform::GFx::Value(true));
        if (apRequest->_Result == ::BSPlatform::BNET_SUCCESS) {
            GetCreationRequest* req = static_cast<GetCreationRequest*>(apRequest);
            BSPlatform::BSCreation rCreation(req->_Creation);
            AddCreationInfoToMap(rCreation);
            Scaleform::GFx::Value newModObj;
            CreationClub_CreationDataMap.GetMember(rCreation.strContentID.c_str(), &newModObj);
            newModObj.SetMember("localVersion", Scaleform::GFx::Value(req->_LocalVersion));
            if (newModObj.IsObject() && rCreation.iVersion != req->_LocalVersion) {
                newModObj.SetMember("needsUpdate", Scaleform::GFx::Value(true));
                Scaleform::GFx::Value entryArray;
                tempCategory.GetMember("entries", &entryArray);
                if (rCreation.IsDownloadable()) {
                    entryArray.PushBack(newModObj);
                }
                BSString260 strmanifestFilename;
                const char* pID = rCreation.strContentID.c_str();
                const char* pDir = sCreationsDownloadDirectory_uValue_str;
                const char* dataDir = BSGameDataSystemUtility::QInstance().cDataDir;
                strmanifestFilename.SPrintF("%s%s/%s-%d.manifest", dataDir, pDir, pID, req->_LocalVersion);
                BSSystemFileStorage manifestFile(strmanifestFilename.c_str(), 0, 0);
                if (manifestFile.IsGood()) {
                    newModObj.SetMember("downloaded", Scaleform::GFx::Value(true));
                    BSScrapArray<BSFixedString> pluginFiles;
                    pluginFiles.pHeap = 0;
                    pluginFiles.kAllocator.data = 0;
                    pluginFiles.kAllocator.capacity = 0;
                    BSTArrayBase_ctor(&pluginFiles.kBase);
                    CreationClubPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
                    for (BSFixedString& pluginFile : pluginFiles) {
                        TESFile* plugin = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pluginFile.QString());
                        if (plugin && plugin->GetChecked()) {
                            newModObj.SetMember("installed", Scaleform::GFx::Value(true));
                        }
                    }
                }
            }
            if (newModObj.IsObject()) {
                Scaleform::GFx::Value descVal;
                UIUtils::CreateManagedString(*CreationClub_ManagerObj.pObjectInterface->pMovieRoot, &descVal, rCreation.strDescription.c_str());
                newModObj.SetMember("description", descVal);
            }
        } else if (apRequest->_Result == ::BSPlatform::BNET_UGC_CONTENT_DOES_NOT_EXIST || apRequest->_Result == ::BSPlatform::BNET_UGC_USER_NOT_ALLOWED_TO_ACCESS_CONTENT) {
            arShouldShowError = false;
        }
        break;
    }
    }
}
}   // namespace ns_CreationClub_HandleAsyncRequests

// @f4 0x140b559b0  game/interface/menus/CreationClubMenu.cpp:1867
namespace ns_CreationClub_HandleAsyncCallbackResults {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* value;
        iterator(T* p) : value(p) {}
        T& operator*() const { return *value; }
        bool operator!=(const iterator& other) const { return value != other.value; }
        iterator& operator++() {
            ++value;
            return *this;
        }
    };
    bool empty() const { return size == 0; }
    T* entries() const { return static_cast<T*>(data); }
    T& operator[](uint32_t index) const { return entries()[index]; }
    iterator begin() const { return empty() ? 0 : entries(); }
    iterator end() const { return empty() ? 0 : entries() + size; }
    void Remove(uint32_t index) {
        if (size == 1) {
            if (data) size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
    T* erase(T* it) {
        uint32_t index = static_cast<uint32_t>(it - entries());
        Remove(index);
        if (!size) return 0;
        return entries() + index;
    }
    void Add(const T& item) {
        struct Functor {
            const void* const* vtable;
            BSTArrayHeapAllocator* allocator;
        };
        Functor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = entries() + index;
            if (slot) *slot = item;
        }
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
    virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface* self, void* data, const char* name, Value* value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* self, void* data, const char* name, const Value& value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* self, Value* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface* self, void* data, Value* result, const char* name, const Value* args, size_t numArgs,
                   bool isDisplayObject);
unsigned int Scaleform_GFx_Value_ObjectInterface_GetArraySize(ObjectInterface* self, void* data);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(ObjectInterface* self, void* data, unsigned int index, Value* value);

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
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int value) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = value; }
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = value; }
    Value(double value) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value() {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 1) != 0; }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const { return GetType() >= VT_Object && GetType() <= VT_Closure; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    void ReleaseManagedValue() {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }
    bool GetMember(const char* name, Value* value) const {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs) {
        return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args, numArgs, IsDisplayObject());
    }
    unsigned int GetArraySize() const { return IsArray() ? Scaleform_GFx_Value_ObjectInterface_GetArraySize(pObjectInterface, mValue.pData) : 0; }
    bool GetElement(unsigned int index, Value* value) const {
        return Scaleform_GFx_Value_ObjectInterface_GetElement(pObjectInterface, mValue.pData, index, value);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

using Scaleform::GFx::Value;


class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    BSStringPool::Entry* pData;
};

class BSString {
public:
    const char* c_str() const { return pString ? pString : ""; }
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class BSFixedLengthString260 {
public:
    BSFixedLengthString260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
extern int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(BSFixedLengthString260* self, const char* apFormat, ...);

class BSSystemFileStorage {
public:
    BSSystemFileStorage(const char* apName, unsigned int aAccessMode, unsigned int aOpenMode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    char storageState[24];
    char TheFile[16];
    bool ReadSupported, WriteSupported, FileIsGood;
};
extern int BTar_Extract(const BSSystemFileStorage& aSource, const char* apDestinationFolder, const void* apExtensionBlacklist,
                         BSSystemFileStorage* apFileManifest);
extern int BSSystemFile_DeleteFileA(const char* apcPath);

class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    char systemState[0x44c];
    char cDataPath[260];
};

class TESDataHandler {
public:
    bool SortAndLoadPluginsFromPluginsFile(bool abSortOnly);
};

namespace BSPlatform {
class BSBethesdaPlatform {
public:
    float GetRequestProgress(unsigned __int64 auiRequestId) const;
};
}  // namespace BSPlatform

namespace CreationClub {
struct AsyncModRequest {
    virtual ~AsyncModRequest();
    unsigned __int64 uiRequestId;
    int eType;
    int eResult;
    const char* pContentId;
    BSString strFilePath;
    char requestData[0xc];
    int eImageState;
};
}  // namespace CreationClub
using CreationClub::AsyncModRequest;

extern BSReadWriteLock CreationClub_AsyncLogLock;
extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
extern BSTArray<AsyncModRequest*> CreationClub_PendingRequests;
extern BSTArray<Value*> CreationClub_QueuedDownloads;
extern Value CreationClub_CreationDataMap;
extern Value CreationClub_ManagerObj;
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char* sCreationsInstallDirectory_uValue_str;
extern bool CreationClub_bChangedPluginOrder;
extern int CreationClub_ModDataInitState;

extern void CreationClub_HandleAsyncRequests(AsyncModRequest* apRequest, Value& arDataObj, bool& arShouldRemoveRequest, bool& arShouldShowError);
extern void CreationClub_ReturnToLoginAfterFailure(int aResult, int aType);
extern void CreationClubPluginUtility_GetManifestFilepath(Value& arModDataObj, BSFixedString& arManifestFile);
extern void CreationClub_DoDeleteCreation(Value& arModEntry);
extern void CreationClub_ShowDetailsPageError(const char* astrErrorText, int aErrorType, int aErrorResult);
extern bool CreationClub_InstallCreation_NoUpdate(Value& arModEntry);
extern void CreationClub_PopulateLibraryPluginList();
extern bool CreationClub_WaitingOnAsyncTask(int aType);
extern void CreationClub_DownloadCreation(Value& arCreation);

template <class T>
inline T Min(T a, T b) {
    return a < b ? a : b;
}
template <class T>
inline T Max(T a, T b) {
    return a > b ? a : b;
}

namespace CreationClub {
void HandleAsyncCallbackResults();
}

// src: PC_PDB_2019 0x140b559b0
void CreationClub::HandleAsyncCallbackResults() {
    BSAutoWriteLock lock(CreationClub_AsyncLogLock);
    for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_AsyncRequestLog.begin(); it != CreationClub_AsyncRequestLog.end();) {
        AsyncModRequest* request = *it;
        Value dataObj;
        // the handler reports through shouldShowError and shouldRemoveRequest; the loop works on its own copies
        bool showError = true;
        bool removeRequest = false;
        bool shouldShowError = showError;
        bool shouldRemoveRequest;
        if (request) {
            CreationClub_CreationDataMap.GetMember(request->pContentId, &dataObj);
            if (request->eResult != 0x145 && (!request->pContentId || !dataObj.IsUndefined())) {
                shouldRemoveRequest = true;
                CreationClub_HandleAsyncRequests(request, dataObj, shouldRemoveRequest, shouldShowError);
                removeRequest = shouldRemoveRequest;
                showError = shouldShowError;
            }
            if (request->eType == 0x12 && !dataObj.IsUndefined()) {
                if (request->eResult == 0x145) {
                    Value prevProgress;
                    dataObj.GetMember("downloadProgress", &prevProgress);
                    unsigned int progress =
                        static_cast<unsigned int>(floorf(BSTSingletonSDMBase_pinstanceS_BSPlatform->GetRequestProgress(request->uiRequestId) * 1.0526316f));
                    progress = Min(Max(progress, 0u), 100u);
                    if (!prevProgress.IsUInt() || progress > prevProgress.GetUInt()) {
                        Value owner;
                        if (dataObj.GetMember("bundleDownloadOwnerID", &owner)) {
                            CreationClub_CreationDataMap.GetMember(owner.GetString(), &owner);
                            owner.SetMember("downloadProgress", Value(progress));
                            owner.SetMember("downloaded", Value(true));
                            owner.SetMember("installed", Value(true));
                        }
                        dataObj.SetMember("downloadProgress", Value(progress));
                    }
                    CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &dataObj, 1);
                } else if (request->eResult == 0) {
                    Value owner;
                    if (dataObj.GetMember("bundleDownloadOwnerID", &owner)) {
                        Value numDownloads;
                        Value totalDownloads;
                        Value undefinedVal;
                        CreationClub_CreationDataMap.GetMember(owner.GetString(), &owner);
                        owner.GetMember("bundleDownloadsFinished", &numDownloads);
                        owner.SetMember("bundleDownloadsFinished", Value(numDownloads.GetUInt() + 1));
                        owner.GetMember("numBundleDownloads", &totalDownloads);
                        if (numDownloads.GetUInt() + 1 == totalDownloads.GetUInt()) {
                            owner.SetMember("downloadProgress", undefinedVal);
                            dataObj.SetMember("bundleDownloadOwnerID", undefinedVal);
                        } else {
                            owner.SetMember("downloadProgress", Value(0u));
                        }
                    }
                    removeRequest = true;
                    BSFixedString strmanifestName;
                    CreationClubPluginUtility_GetManifestFilepath(dataObj, strmanifestName);
                    int extractResult = 0;
                    {
                        BSSystemFileStorage sourceFile(request->strFilePath.c_str(), 0, 0);
                        BSSystemFileStorage manifestFile(strmanifestName.QString(), 1, 2);
                        if (sourceFile.IsGood() && manifestFile.IsGood()) {
                            const char* dataFolder = sCreationsInstallDirectory_uValue_str;
                            BSFixedLengthString260 strExtractPath;
                            BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&strExtractPath, "%s%s", BSGameDataSystemUtility::QInstance().cDataPath, dataFolder);
                            extractResult = BTar_Extract(sourceFile, strExtractPath.c_str(), 0, &manifestFile);
                        }
                    }
                    BSSystemFile_DeleteFileA(request->strFilePath.c_str());
                    if (extractResult != 0) {
                        Value undefinedVal;
                        dataObj.SetMember("downloadProgress", undefinedVal);
                        CreationClub_DoDeleteCreation(dataObj);
                        CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &dataObj, 1);
                        switch (extractResult) {
                        case 1:
                        case 2:
                            CreationClub_ShowDetailsPageError("$DetailsPageError_ExtractInvalidMod", ::CreationClub::ART_NONE, ::BSPlatform::BNET_NONE);
                            break;
                        case 3:
                        case 4:
                        case 5:
                            CreationClub_ShowDetailsPageError("$DetailsPageError_Generic", ::CreationClub::ART_NONE, ::BSPlatform::BNET_NONE);
                            break;
                        case 6:
                            CreationClub_ShowDetailsPageError("$DetailsPageError_ModTooLarge", ::CreationClub::ART_NONE, ::BSPlatform::BNET_NONE);
                            break;
                        }
                    } else {
                        CreationClub_InstallCreation_NoUpdate(dataObj);
                        Value undefinedVal;
                        dataObj.SetMember("downloadProgress", undefinedVal);
                        dataObj.SetMember("update_wasDisabled", undefinedVal);
                        dataObj.SetMember("downloaded", Value(true));
                        dataObj.SetMember("needsUpdate", Value(false));
                        Value version;
                        dataObj.GetMember("version", &version);
                        dataObj.SetMember("localVersion", Value(version.GetInt()));
                        CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &dataObj, 1);
                        CreationClub_PopulateLibraryPluginList();
                        BSTSingletonSDMBase_pinstanceS_TESDataHandler->SortAndLoadPluginsFromPluginsFile(true);
                        CreationClub_bChangedPluginOrder = true;
                    }
                } else {
                    switch (request->eResult) {
                    case 0xf:
                        break;
                    case 0x10d:
                        CreationClub_ShowDetailsPageError("$DetailsPageError_ModDeleted", ::CreationClub::ART_NONE, ::BSPlatform::BNET_NONE);
                        break;
                    case 0x114:
                        CreationClub_ShowDetailsPageError("$DetailsPageError_ModDownloadFail", ::CreationClub::ART_NONE, ::BSPlatform::BNET_NONE);
                        break;
                    default:
                        CreationClub_ShowDetailsPageError("$DetailsPageError_Generic", 0x12, request->eResult);
                        break;
                    }
                    BSSystemFile_DeleteFileA(request->strFilePath.c_str());
                    CreationClub_DoDeleteCreation(dataObj);
                    Value tempVal;
                    dataObj.SetMember("downloadProgress", tempVal);
                    CreationClub_ManagerObj.Invoke("onDataObjectChange", 0, &dataObj, 1);
                    showError = false;
                    removeRequest = true;
                }
            } else if ((request->eType == 0xe || request->eType == 0xf) && request->eImageState == 4) {
                if (request->eType == 0xe && dataObj.IsObject()) {
                    dataObj.SetMember("imageLoadState", Value(0.0));
                } else if (request->eType == 0xf) {
                    Value detailImagesArray;
                    Value detailImagesData;
                    dataObj.GetMember("detailedImages", &detailImagesArray);
                    unsigned int numImages = detailImagesArray.GetArraySize();
                    for (unsigned int i = 0; i < numImages; ++i) {
                        Value tempVal;
                        detailImagesArray.GetElement(i, &detailImagesData);
                        detailImagesData.GetMember("imageTextureName", &tempVal);
                        if (_stricmp(tempVal.GetString(), request->strFilePath.c_str()) == 0) {
                            detailImagesData.SetMember("imageLoadState", Value(0.0));
                        }
                    }
                }
                showError = false;
                removeRequest = true;
            }
        } else {
            removeRequest = true;
        }
        if (request && showError && request->eResult != 0 && request->eResult != 0x145) {
            CreationClub_ReturnToLoginAfterFailure(request->eResult, request->eType);
            it = CreationClub_AsyncRequestLog.end();
        } else if (removeRequest) {
            delete request;
            it = CreationClub_AsyncRequestLog.erase(it.value);
        } else {
            ++it;
        }
    }
    if (!CreationClub_WaitingOnAsyncTask(::CreationClub::ART_DOWNLOAD_CREATION) && CreationClub_QueuedDownloads.size > 0) {
        CreationClub_DownloadCreation(*CreationClub_QueuedDownloads[0]);
        Value* creation = CreationClub_QueuedDownloads[0];
        if (creation) {
            creation->~Value();
            MemoryManager::Instance().Deallocate(creation, false);
        }
        CreationClub_QueuedDownloads.Remove(0);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = CreationClub_PendingRequests.begin(), end = CreationClub_PendingRequests.end(); it != end; ++it) {
        CreationClub_AsyncRequestLog.Add(*it);
    }
    CreationClub_PendingRequests.Clear();
    if (CreationClub_ModDataInitState == 1 && !CreationClub_WaitingOnAsyncTask(::CreationClub::ART_GET_DOWNLOADED_CREATION_INFO) && !CreationClub_WaitingOnAsyncTask(::CreationClub::ART_CATEGORY_REFRESH)) {
        Value temp;
        CreationClub_ManagerObj.Invoke("onInitDataComplete", 0, &temp, 1);
        CreationClub_ModDataInitState = 2;
    }
}
}   // namespace ns_CreationClub_HandleAsyncCallbackResults
