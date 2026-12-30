#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>

// src: PC_PDB_2019 0x140b69f40 (function name, parameters and the locals strmanifestName, manifestFile, pluginFiles,
// strPath, wasDisabledVal and undefVal)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (class BSFixedString: its default constructor 0x141b41ca0, destructor 0x141b41e60, QString
// 0x141b41fe0 and conversion to const char* 0x140003270); src: PDB 1.10.155 (the member)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;
    operator const char*() const { return QString(); }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (BSTArrayConstIterator: the member, the constructor, the declared destructor and operator!=)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (BSTArrayIterator: the constructor, the declared destructor and the operators the loops use)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: its constructor, destructor, DestructItems and
// begin() / end())
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (TAllocator::QBuffer())
        {
            DestructItems(0, size);
            TAllocator::Deallocate();
            size = 0;
        }
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(TAllocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(TAllocator::data) + size); }

private:
    void DestructItems(uint32_t auiFirst, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(TAllocator::QBuffer()) + auiFirst;
        for (uint32_t uiItem = 0; uiItem < auiCount; ++uiItem)
            pItems[uiItem].~T();
    }
};

// src: PC_PDB_2019 (class BSScrapArray); src: PDB 1.10.155 (its constructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (FixedLengthMemoryManagementPol: the member, the constructor, the destructor and Deallocate)
template <class T, unsigned int CAPACITY>
class FixedLengthMemoryManagementPol
{
protected:
    FixedLengthMemoryManagementPol() {}
    ~FixedLengthMemoryManagementPol() {}
    void Deallocate(T*& arpString) { arpString = 0; }

public:
    T pMemberString[CAPACITY];
};

// src: PDB 1.10.155 (BSStringT over its memory policy: the members, the constructor, the destructor, QString and the
// conversion to const char*); src: PC_PDB_2019 0x140046b70 (SPrintF)
template <class T, unsigned int CAPACITY, template <class, unsigned int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            TMemoryPolicy<T, CAPACITY>::Deallocate(pString);
    }

    const T* QString() const { return pString ? pString : ""; }
    operator const T*() const { return QString(); }
    int SPrintF(const char* apPattern, ...);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (BSStaticStringT and its constructor)
template <unsigned int CAPACITY>
class BSStaticStringT : public BSStringT<char, CAPACITY, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
};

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
                bool GetMember(void*, const char*, Value*, bool) const;
                bool SetMember(void*, const char*, const Value&, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Boolean = 2,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsBool() const { return GetType() == VT_Boolean; }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline bool GetBool() const { return mValue.BValue; }

            __forceinline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

        protected:
            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                bool BValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PC_PDB_2019 (class BSSystemFile, its enums in BSSystemFileStorage's constructor); src: PDB 1.10.155 (the
// enumerators the code uses)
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

// src: PC_PDB_2019 (class BSSystemFileStorage: its constructor 0x141b62a60, IsGood 0x141b62b10 and virtual destructor
// 0x141b62ae0); src: PDB 1.10.155 (its size)
class BSSystemFileStorage
{
public:
    BSSystemFileStorage(const char* apName, BSSystemFile::AccessMode aeAccess, BSSystemFile::OpenMode aeOpen);
    virtual ~BSSystemFileStorage();

    bool IsGood() const;

    char unknown008[0x30];
};

// src: PC_PDB_2019 (enum NiFile::OpenMode, in TESFile's constructor); src: PDB 1.10.155 (the enumerator)
class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0
    };
};

class BSFile;

// src: PC_PDB_2019 (class TESFile: its constructor 0x14012d740, AddToDataHandler 0x140130570, SetChecked 0x140132020
// and IsOpen 0x14012ed60); src: PDB 1.10.155 (the member m_pFile and the size)
class TESFile
{
public:
    TESFile(const char* apPath, const char* apFileName, unsigned int auiBufferBytes, NiFile::OpenMode aeMode,
            TESFile* apParent);

    bool IsOpen() { return m_pFile != 0; }
    void AddToDataHandler();
    void SetChecked(bool abChecked);

    char unknown000[0x50];
    BSFile* m_pFile;
    char unknown058[0x368];
};

// src: PC_PDB_2019 0x140115390 (TESDataHandler::GetListFile)
class TESDataHandler
{
public:
    TESFile* GetListFile(const char* apFileName);
};

// src: PC_PDB_2019 (enum WARNING_TYPES, in CreateOKMessage's decorated name); src: PDB 1.10.155 (the enumerator)
enum WARNING_TYPES
{
    WARN_MENUS = 0x14
};

class IMessageBoxCallback;

// src: PC_PDB_2019 0x1412ada10 (MessageMenuManager::CreateOKMessage)
class MessageMenuManager
{
public:
    void CreateOKMessage(const char* apTitle, const char* apText, IMessageBoxCallback* apHandler, WARNING_TYPES aeType,
                         bool abUnique);
};

// src: PC_PDB_2019 0x14292ca40 (BSGameDataSystemUtility::QInstance); src: PDB 1.10.155 (the member
// cModsStagingDirectory)
class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance();

    char unknown000[0x44c];
    char cModsStagingDirectory[260];
};

// The two singletons' instance pointers, each read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr, one per
// instance (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;        // TESDataHandler's pinstanceS (src: PDB 1.10.155)
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;    // MessageMenuManager's pinstanceS (src: PDB 1.10.155)

// src: PC_PDB_2019 0x140b64460, 0x140b64670
namespace ModManagerPluginUtility
{
    void GetManifestFilepath(Scaleform::GFx::Value& arModData, BSFixedString& arFilepath);
    void GetPluginFilesFromManifest(const BSSystemFileStorage& arManifest, BSScrapArray<BSFixedString>& arPluginFiles);
}

// src: PC_PDB_2019 0x140b64cf0 (CanInstallPlugin)
namespace ModManager
{
    bool CanInstallPlugin(TESFile* apFile);
    bool InstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry);
}

// src: PC_PDB_2019 0x140b69f40
bool ModManager::InstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry)
{
    bool bInstalled = true;

    BSFixedString strmanifestName;
    ModManagerPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
    BSSystemFileStorage manifestFile(strmanifestName.QString(), BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE);
    if (manifestFile.IsGood())
    {
        BSScrapArray<BSFixedString> pluginFiles;
        ModManagerPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);

        for (BSTArrayIterator<BSFixedString> itFile = pluginFiles.begin(); bInstalled && itFile != pluginFiles.end(); ++itFile)
        {
            TESFile* pFile = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(*itFile);
            if (!pFile)
            {
                BSStaticStringT<260> strPath;
                strPath.SPrintF("%sdata/", BSGameDataSystemUtility::QInstance().cModsStagingDirectory);
                pFile = new TESFile(strPath, *itFile, 0x4000, NiFile::READ_ONLY, 0);
                if (pFile->IsOpen())
                    pFile->AddToDataHandler();
            }

            if (!ModManager::CanInstallPlugin(pFile))
            {
                bInstalled = false;
                BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage("", "$CantInstallMod_Dependency", 0, WARN_MENUS, false);
            }
        }

        Scaleform::GFx::Value wasDisabledVal;
        if (arModEntry.GetMember("update_wasDisabled", &wasDisabledVal) && wasDisabledVal.IsBool() &&
            wasDisabledVal.GetBool())
            bInstalled = false;

        for (BSTArrayIterator<BSFixedString> itFile = pluginFiles.begin(); bInstalled && itFile != pluginFiles.end(); ++itFile)
        {
            TESFile* pFile = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(*itFile);
            if (pFile)
                pFile->SetChecked(true);
        }

        if (bInstalled)
        {
            Scaleform::GFx::Value undefVal;
            arModEntry.SetMember("uninstallQueued", undefVal);
            arModEntry.SetMember("installQueued", true);
        }
    }

    return bInstalled;
}
