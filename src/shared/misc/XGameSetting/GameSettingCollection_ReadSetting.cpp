#include "f4_common.h"
#include "Setting.h"

class BSFixedString
{
public:
	BSFixedString(const char* apString);
	~BSFixedString();

	void* pData;
};

// BSTBTreePolicy<BSFixedString, Setting*, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>
// ::ExtractValueFunctor: stores the found value.
struct SettingExtractValueFunctor
{
	Setting** ppValue;
};

// BSTBTreePolicy<...>::Search<ExtractValueFunctor>(const Node*, const BSFixedString&, ExtractValueFunctor&), by placeholder:
// its policy's Entry type (SettingCollectionMap<Setting>::Entry) is not in Setting.h yet.
bool BSTBTreePolicy_Search_Setting(const void* apNode, const BSFixedString& arKey, SettingExtractValueFunctor& arFunctor);

// The BSTBTree in SettingCollectionMap::Settings: its root node is at +0x10.
struct SettingBTree
{
	void Find(const BSFixedString& arKey, Setting*& arpValue) const
	{
		SettingExtractValueFunctor functor = { &arpValue };
		if (pRoot)
			BSTBTreePolicy_Search_Setting(pRoot, arKey, functor);
	}

	uint8_t pad00[0x10];
	const void* pRoot;
};

// src: PC_PDB_2019 0x140254c10 (Shared/Misc/XGameSetting.cpp)
bool GameSettingCollection::ReadSetting(TESFile* apFile, const char* apKey)
{
	pHandle = apFile;
	bool bResult = false;
	pSettingFile[0] = '\0';
	Setting* pSetting = 0;
	((const SettingBTree*)Settings)->Find(BSFixedString(apKey), pSetting);
	if (pSetting)
		bResult = ReadSetting(*pSetting);
	Close();
	return bResult;
}
