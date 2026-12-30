// Functions of shared/formcomponents/TESForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <stdint.h>
#include "BaseFormComponent.h"

// @f4 0x140153710  shared/formcomponents/TESForm.cpp:2123
class TESFile
{
public:
	TESFile* GetThreadSafeParent();
	bool GetMaster() const;
};

class TESForm;

class TESFileArray
{
	friend class TESForm;
	friend class TESFileContainer;

protected:
	const TESFileArray* Add(TESFile* apFile) const;
	const TESFileArray* Remove(TESFile* apFile) const;
	const TESFileArray* RemoveNonMasters() const;
	static const TESFileArray* AddNew(TESFile* apFile);

public:
	TESFile* GetAt(uint32_t auiIndex) const { return pData[auiIndex]; }
	uint32_t GetSize() const { return uiSize; }

	TESFile** pData;
	uint32_t uiSize;
};

class TESFileContainer
{
public:
	void RemoveNonMasters()
	{
		if (pArray)
			pArray = pArray->RemoveNonMasters();
	}

	void AddFile(TESFile* apFile)
	{
		if (pArray)
			pArray = pArray->Add(apFile);
		else
			pArray = TESFileArray::AddNew(apFile);
	}

	void RemoveLast()
	{
		if (pArray)
			pArray = pArray->Remove(pArray->GetAt(pArray->GetSize() - 1));
	}

	const TESFileArray* pArray;
};

extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
	uint32_t uiValue;
};


class TESForm : public BaseFormComponent
{
public:
	void SetFile(TESFile* apFile);

	TESFileContainer SourceFiles;
	uint32_t iFormFlags;
	uint32_t iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
};

// src: PC_PDB_2019 0x140153710
void TESForm::SetFile(TESFile* apFile)
{
	SavedContext ksaved = { etMemContextS };
	etMemContextS = 0x62;
	if (apFile)
	{
		TESFile* pparent = apFile->GetThreadSafeParent();
		if (pparent)
			apFile = pparent;
	}
	if (apFile)
	{
		bool bmaster = apFile->GetMaster();
		const TESFileArray* parray = SourceFiles.pArray;
		if (bmaster)
		{
			if (parray)
				SourceFiles.pArray = parray->RemoveNonMasters();
			parray = SourceFiles.pArray;
		}
		if (parray)
			SourceFiles.pArray = parray->Add(apFile);
		else
			SourceFiles.pArray = TESFileArray::AddNew(apFile);
	}
	else if (SourceFiles.pArray)
	{
		SourceFiles.pArray = SourceFiles.pArray->Remove(SourceFiles.pArray->GetAt(SourceFiles.pArray->GetSize() - 1));
	}
	etMemContextS = ksaved.uiValue;
}
