// GameScript::`anonymous namespace'::GetGameSettingValue<const char*> (BGSGameBindings.cpp).
// Target keeps GameScript_GetGameSettingValue_char because the original anonymous-namespace hash (?A0x5ee126cb) is path-specific.
// src: PC_PDB_2019 0x1413c7120
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSScript {
namespace Internal {
// BSScript_ICachedErrorMessage.h only specializes const char* so far; this function instantiates char*.
template <>
class CachedErrorMessageImpl<char*> : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(char* apMessage) : Message(apMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    char* Message;
    BSFixedString sCachedValue;
};
}
}

namespace {

struct ExtractValueFunctor {
    Setting** pValue;
};

// Setting.h keeps SettingCollectionMap::Settings[0x20] opaque; the BSTBTree root node pointer sits at +0x10.
struct SettingTreeProxy {
    uint8_t unk00[0x10];
    void* pRoot;
};

}

bool BSTBTreePolicy_Search_Setting(const void* apNode, const BSFixedString& arKey, ExtractValueFunctor& arFunctor);

namespace {

// InitCollection and pCollection are protected static members on SettingT<GameSettingCollection>.
struct GameSettingCollectionAccess : SettingT<GameSettingCollection> {
    static GameSettingCollection* GetCollection() {
        InitCollection();
        return pCollection;
    }
};

static bool SearchSettingTree(SettingTreeProxy* apTree, const BSFixedString& arKey, Setting*& arpSetting) {
    ExtractValueFunctor functor;
    functor.pValue = &arpSetting;
    if (apTree->pRoot) {
        return BSTBTreePolicy_Search_Setting(apTree->pRoot, arKey, functor);
    }
    return false;
}

static Setting* GetSettingPtr(GameSettingCollection* apCollection, const char* apKey) {
    Setting* pSetting = 0;
    SearchSettingTree(reinterpret_cast<SettingTreeProxy*>(apCollection->Settings), BSFixedString(apKey), pSetting);
    return pSetting;
}

}

void GameScript_GetGameSettingValue_char(
    const char* asSettingName,
    Setting::SETTING_TYPE aeType,
    const char* asTypeString,
    const BSScript::IVirtualMachine* apVM,
    unsigned int auiStackID,
    const char*& arRetVal)
{
    GameSettingCollection* pCollection = GameSettingCollectionAccess::GetCollection();
    Setting* pSetting = GetSettingPtr(pCollection, asSettingName);
    if (pSetting) {
        if (Setting::DataType(pSetting->pKey) == aeType) {
            arRetVal = pSetting->uValue.str;
            return;
        }
        char sbuffer[1024];
        FormatTextBuffer(sbuffer, sizeof(sbuffer), "Game setting \"%s\" is not a %s", asSettingName, asTypeString);
        BSScript::Internal::CachedErrorMessageImpl<char*> kMessage(sbuffer);
        apVM->PostCachedErrorToLogger(kMessage, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        char sbuffer[1024];
        FormatTextBuffer(sbuffer, sizeof(sbuffer), "Game setting \"%s\" does not exist", asSettingName);
        BSScript::Internal::CachedErrorMessageImpl<char*> kMessage(sbuffer);
        apVM->PostCachedErrorToLogger(kMessage, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}
