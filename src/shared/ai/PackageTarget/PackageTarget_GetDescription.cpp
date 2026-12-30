#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"

// The shared empty string handed out instead of a null pointer.
extern const char str_empty[];
// ": " separator before a keyword's editor ID.
extern const char str_empty_29[];
// The null reference handle's bits (BSUntypedPointerHandle<21,5>::hNull).
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
// Display names of PACKAGE_OBJECT_TYPE and PACK_INTERRUPT_TARGET.
extern const char* PackageObjectTypeNames[];
extern const char* PackageInterruptTarget_Names[];

// src: PC_PDB_2019 DynamicMemoryManagementPol<char,-1>
template <class T, int N> class DynamicMemoryManagementPol
{
protected:
    size_t Allocate(size_t auiRequested, T*& arBuffer)
    {
        size_t uiCount = auiRequested;
        if (uiCount > size_t(N)) uiCount = size_t(N);
        arBuffer = static_cast<T*>(MemoryManager::Instance().Allocate(uiCount * sizeof(T), 0, false));
        return arBuffer ? uiCount : 0;
    }
};

template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T,N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString) MemoryManager::Instance().Deallocate(pString, false);
    }
    const T* QString() const { return pString ? pString : str_empty; }
    bool Set(const T* apString, size_t auiLength)
    {
        size_t uiSourceLength = apString ? strlen(apString) : 0;
        if (!auiLength) auiLength = uiSourceLength + 1;
        else ++auiLength;
        T* pOld = pString;
        if (auiLength > sMaxLen)
        {
            size_t uiAllocated = this->Allocate(auiLength, pString);
            unsigned short sAllocated = 0xffff;
            if (uiAllocated <= 0xffff) sAllocated = static_cast<unsigned short>(uiAllocated);
            sMaxLen = sAllocated;
            if (auiLength > sMaxLen) auiLength = sMaxLen;
        }
        if (auiLength <= uiSourceLength) uiSourceLength = auiLength - 1;
        if (pString)
        {
            if (apString)
            {
                if (sMaxLen >= 1)
                {
                    size_t uiDestSize = uiSourceLength;
                    if (uiDestSize > sMaxLen) uiDestSize = sMaxLen;
                    if (apString + uiSourceLength > pString && pString + uiDestSize > apString)
                        memmove_s(pString, uiDestSize, apString, uiSourceLength);
                    else
                        memcpy_s(pString, uiDestSize, apString, uiSourceLength);
                    pString[uiSourceLength] = 0;
                    unsigned short sNewLen = 0xffff;
                    if (uiSourceLength <= 0xffff) sNewLen = static_cast<unsigned short>(uiSourceLength);
                    sLen = sNewLen;
                }
                else sLen = 0;
            }
            else if (auiLength)
            {
                pString[0] = 0;
                sLen = 0;
            }
            else
            {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
            if (pOld != pString && pOld)
                MemoryManager::Instance().Deallocate(pOld, false);
        }
        return uiSourceLength != 0;
    }
    int VSPrintF(const T* apFormat, va_list aArgs)
    {
        T buffer[0x1000];
        if (strlen(apFormat) > 0x1000)
            const_cast<T*>(apFormat)[0xfff] = 0;
        int iResult = vsprintf_s(buffer, sizeof(buffer), apFormat, aArgs);
        Set(buffer, 0);
        return iResult;
    }
    int SPrintF(const T* apFormat, ...)
    {
        va_list args;
        va_start(args, apFormat);
        int iResult = VSPrintF(apFormat, args);
        va_end(args);
        return iResult;
    }
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
// src: PC_PDB_2019 0x14000a2c0, 0x14000a3b0; src: PDB 1.10.155 (NiPointer<TESObjectREFR>: member, constructors, conversion and dereference)
template <class T> class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	NiPointer(T* apObject) : m_pObject(apObject)
	{
		if (m_pObject)
			m_pObject->IncRefCount();
	}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};


// src: PC_PDB_2019 0x14000ac90; src: PDB 1.10.155 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer, the const-reference overload)
template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::Entry: members, IsValid, IsInUse and QAge)
template <class Handle> class BSPointerHandleManager
{
public:
	class Entry
	{
	public:
		bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
		unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
		unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }

		unsigned int iHandleEntryBits;
		NiPointer<BSHandleRefObject> spPointer;
	};
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries, read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ac90; src: PDB 1.10.155 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer with its parameters, the const-reference overload)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
	if (aHandle.iBits)
	{
		const unsigned int uiIndex = aHandle.iBits & 0x1fffff;
		const unsigned int uiAge = aHandle.iBits & 0x3e00000;
		const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
		if (!rEntry.IsValid(uiAge) || spSmartPointerOut->m_uiRefCount >> 11 != uiIndex)
			spSmartPointerOut = 0;
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut.m_pObject != 0;
}

template <class Interface> class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T,Manager>>: base and constructor from a handle)
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
	BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
	{
		BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
	}
};

// src: PDB 1.10.155 (TESObjectCELL: base TESForm, size 0xf0)
class TESObjectCELL : public TESForm
{
public:
	uint8_t unknown020[0xd0];
};

class TESQuest;

class BGSBaseAlias
{
public:
	virtual ~BGSBaseAlias();

	BSFixedString AliasName;
	TESQuest* pOwningQuest;
	unsigned int uiAliasID;
	unsigned int uiFlags;
	unsigned short eFillType;
	uint8_t unknown022[0x6];
};

// src: PC_PDB_2019 0x1405d98e0; src: PDB 1.10.155 (TESQuest::GetAlias)
class TESQuest : public TESForm
{
public:
	BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;

	uint8_t unknown020[0x2d0];
};

// src: PDB 1.10.155 (TESPackage: pOwnerQuest)
class TESPackage : public TESForm
{
public:
	uint8_t unknown020[0x50];
	TESQuest* pOwnerQuest;
	uint8_t unknown078[0x50];
};


// src: PDB 1.10.155 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
	PTT_NONE = -1,
	PTT_REFERENCE = 0,
	PTT_OBJECT = 1,
	PTT_TYPE = 2,
	PTT_LINKEDREF = 3,
	PTT_REF_ALIAS = 4,
	PTT_INTERRUPT_DATA = 5,
	PTT_SELF = 6,
	PTT_KEYWORD = 7,
	PTT_REF_COLLECTION = 8
};

// src: PDB 1.10.155 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
	POTYPE_NONE = 0,
	POTYPE_ACTI = 1,
	POTYPE_ARMO = 2,
	POTYPE_BOOK = 3,
	POTYPE_CONT = 4,
	POTYPE_DOOR = 5,
	POTYPE_INGR = 6,
	POTYPE_LIGH = 7,
	POTYPE_MISC = 8,
	POTYPE_FLOR = 9,
	POTYPE_FURN = 10,
	POTYPE_WEAP = 11,
	POTYPE_AMMO = 12,
	POTYPE_KEYM = 13,
	POTYPE_ALCH = 14,
	POTYPE_FOOD = 15,
	POTYPE_CLOT = 0x10,
	POTYPE_WEAR = 0x11,
	POTYPE_WEAP_NONE = 0x12,
	POTYPE_WEAP_MELEE = 0x13,
	POTYPE_WEAP_RANGED = 0x14,
	POTYPE_SPELL = 0x15,
	POTYPE_SPELL_RANGED = 0x16,
	POTYPE_SPELL_TOUCH = 0x17,
	POTYPE_SPELL_SELF = 0x18,
	POTYPE_ACTOR = 0x19,
	POTYPE_FURN_BED = 0x1a,
	POTYPE_FURN_CHAIR = 0x1b,
	POTYPE_SHOUT = 0x1c,
	POTYPE_HEADTRACK = 0x1d,
	POTYPE_COUNT = 0x1e
};

// src: PDB 1.10.155 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
	PIT_NONE = -1,
	PIT_SPECTATOR_THREATREF = 0,
	PIT_OBSERVEDEAD_DEADREF = 1,
	PIT_GUARDWARN_GUARDEDREF = 2,
	PIT_GUARDWARN_TRESPASSERREF = 3,
	PIT_COMBAT_TARGETREF = 4,
	PIT_COMMAND_TRAVEL_DESTINATION = 5,
	PIT_COMMAND_ACTIVATE_TARGET = 6,
	PIT_WORKSTATION_LEFT = 7,
	PACK_INTERRUPT_TARGET_COUNT = 8
};

// src: PC_PDB_2019 0x14072a210, 0x140729530, 0x140729550, 0x1407295e0, 0x140729600, 0x1407295d0; src: PDB 1.10.155 (PackageTarget: members and the getters GetDescription calls)
class PackageTarget
{
public:
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
	TESForm* GetTargObject() const;
	PACKAGE_OBJECT_TYPE GetTargObjectType() const;
	BGSKeyword* GetTargLinkedRefKeyword() const;
	BGSKeyword* GetTargKeyword() const;
	int GetTargValue() const;
	PACK_TARG_TYPE GetTargType() const;
	PACK_INTERRUPT_TARGET GetTargInterruptData() const;

	void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>& aString, TESForm* apParentForm) const;

	unsigned char eTargType;
	uint8_t unknown001[0x7];
	union
	{
		unsigned int iRefHandle;
		TESForm* pObject;
		TESForm* pRefOrObj;
		PACKAGE_OBJECT_TYPE eObjType;
		unsigned int uiAliasID;
		PACK_INTERRUPT_TARGET eInterruptTarg;
	};
	int iValue;
};

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PackageTarget::GetTargReference() const
{
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
	hRef.iBits = (eTargType == PTT_REFERENCE) ? iRefHandle : BSUntypedPointerHandle_21_5_hNull;
	return hRef;
}

TESForm* PackageTarget::GetTargObject() const { return (eTargType == PTT_OBJECT) ? pObject : 0; }

PACKAGE_OBJECT_TYPE PackageTarget::GetTargObjectType() const { return (eTargType == PTT_TYPE) ? eObjType : POTYPE_NONE; }

BGSKeyword* PackageTarget::GetTargLinkedRefKeyword() const { return (eTargType == PTT_LINKEDREF) ? static_cast<BGSKeyword*>(pObject) : 0; }

BGSKeyword* PackageTarget::GetTargKeyword() const { return (eTargType == PTT_KEYWORD) ? static_cast<BGSKeyword*>(pObject) : 0; }

int PackageTarget::GetTargValue() const { return iValue; }

PACK_TARG_TYPE PackageTarget::GetTargType() const { return static_cast<PACK_TARG_TYPE>(eTargType); }

PACK_INTERRUPT_TARGET PackageTarget::GetTargInterruptData() const { return (eTargType == PTT_INTERRUPT_DATA) ? eInterruptTarg : PIT_NONE; }

// src: PC_PDB_2019 0x140729bc0
void PackageTarget::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>& aString, TESForm* apParentForm) const
{
	BSStringT<char, -1, DynamicMemoryManagementPol> svalueText;
	switch (GetTargType())
	{
	case PTT_REFERENCE:
		{
			BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(GetTargReference());
			if (GetTargValue() > 0)
				svalueText.SPrintF("%d units from ", GetTargValue());
			aString.SPrintF("%s'%s' in '%s'", svalueText.QString(), spref ? spref->GetFormEditorID() : "(none)", spref ? (spref->pParentCell ? spref->pParentCell->GetFormEditorID() : "(none)") : "(none)");
		}
		break;
	case PTT_OBJECT:
		if (GetTargValue() > 0)
			svalueText.SPrintF("%d x ", GetTargValue());
		if (GetTargObject())
		{
			unsigned int formID = GetTargObject()->GetFormID();
			const char* valueString = svalueText.QString();
			const char* objectName = GetTargObject()->GetFormEditorID();
			aString.SPrintF("%s%s (%08X)", valueString, objectName, formID);
		}
		else
			aString.SPrintF("(no object)");
		break;
	case PTT_TYPE:
		if (GetTargValue() > 0 && GetTargObjectType() != POTYPE_NONE)
			svalueText.SPrintF(" of value %d", GetTargValue());
		aString.SPrintF("%s%s", PackageObjectTypeNames[GetTargObjectType()], svalueText.QString());
		break;
	case PTT_LINKEDREF:
		aString.SPrintF("Linked Reference%s%s", GetTargLinkedRefKeyword() ? str_empty_29 : str_empty, GetTargLinkedRefKeyword() ? GetTargLinkedRefKeyword()->GetFormEditorID() : str_empty);
		break;
	case PTT_KEYWORD:
		{ bool bHasKeyword = GetTargKeyword() != 0; aString.SPrintF("Keyword%s%s", bHasKeyword ? str_empty_29 : str_empty, bHasKeyword ? GetTargKeyword()->GetFormEditorID() : str_empty); }
		break;
	case PTT_REF_ALIAS:
		{
			const char* pAliasName = "<error! non-quest pkg>";
			if (apParentForm && apParentForm->cFormType == 0x52 && static_cast<TESPackage*>(apParentForm)->pOwnerQuest)
			{
				BGSBaseAlias* pAlias = static_cast<TESPackage*>(apParentForm)->pOwnerQuest->GetAlias(uiAliasID);
				pAliasName = pAlias ? pAlias->AliasName.QString() : "<NONE>";
			}
			aString.SPrintF("Alias: %s", pAliasName);
		}
		break;
	case PTT_REF_COLLECTION:
		{
			const char* pAliasName = "<error! non-quest pkg>";
			if (apParentForm && apParentForm->cFormType == 0x52 && static_cast<TESPackage*>(apParentForm)->pOwnerQuest)
			{
				BGSBaseAlias* pAlias = static_cast<TESPackage*>(apParentForm)->pOwnerQuest->GetAlias(uiAliasID);
				pAliasName = pAlias ? pAlias->AliasName.QString() : "<NONE>";
			}
			aString.SPrintF("Alias: %s [item #%d]", pAliasName, GetTargValue());
		}
		break;
	case PTT_INTERRUPT_DATA:
		aString.Set(PackageInterruptTarget_Names[eInterruptTarg], 0);
		break;
	case PTT_SELF:
		aString.SPrintF("Self");
		break;
	}
}
