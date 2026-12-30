// Functions of shared/formcomponents/TESForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include <windows.h>
#include <stddef.h>
#include <intrin.h>
#include "shared/TESDataHandler.h"
#include "shared/ScatterTableEntry.h"
#include "shared/PolymorphicObject.h"
#include "shared/HashEntry.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ManagedObject.h"
#include "BSTArray_inst.h"
#include "shared/ScatterEntry.h"
#include "shared/MapEntry.h"
#include "shared/BSFixedString_dtor_.h"
#include "fields/BSVMLoadTask.h"
#include "types/BSStorage.h"
#include "types/BSVMLoadTask.h"
#include "types/BGSSaveGameBuffer.h"
#include "shared/TableEntry.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveLoadGame.h"
#include "types/FORM.h"
#include "types/IFormFactory.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x140151af0  shared/formcomponents/TESForm.cpp:386
namespace ns_IFormFactory_dtor {
// Object whose vtable is installed here (src: RTTI IFormFactory).
struct IFormFactory {
    const void* const* vtable;
};

// vtable of IFormFactory (src: RTTI .?AVIFormFactory@@)
extern const void* const IFormFactory_vftable[];

// src: RTTI (constructor of IFormFactory with nothing to do but install its vtable)
void ConstructIFormFactory(IFormFactory* object)
{
    object->vtable = IFormFactory_vftable;
}
}   // namespace ns_IFormFactory_dtor

// @f4 0x140151b10  shared/formcomponents/TESForm.cpp:449
namespace ns_IFormFactory_GetObjectName {
// IFormFactory, virtual function slot 4 (RTTI). Not implemented in this
// build: returns 0.
class IFormFactory
{
public:
    virtual int GetObjectName();
};

int IFormFactory::GetObjectName()
{
    return 0;
}
}   // namespace ns_IFormFactory_GetObjectName

// @f4 0x140151b20  shared/formcomponents/TESForm.cpp:454
// Number of bytes in this record's serialised form.
uint32_t IFormFactory_GetObjectType()
{
    return 0x7e;
}

// @f4 0x140151b30  shared/formcomponents/TESForm.cpp:459
// Returns the constant slot count 9.
int IFormFactory_GetObjectCategory()
{
    return 9;
}

// @f4 0x140151b40  shared/formcomponents/TESForm.cpp:464
// IFormFactory virtual slot 7 (src: RTTI): null stub that returns zero.
int IFormFactory_GetPropertyBridge()
{
    return 0;
}

// @f4 0x140151b50  shared/formcomponents/TESForm.cpp:387
namespace ns_IFormFactory_IFactoryVisitor_dtor {
// Object whose vtable is installed here (src: RTTI IFormFactory::IFactoryVisitor).
struct IFormFactory_IFactoryVisitor {
    const void* const* vtable;
};

// vtable of IFormFactory::IFactoryVisitor (src: RTTI .?AVIFactoryVisitor@IFormFactory@@)
extern const void* const IFormFactory_IFactoryVisitor_vftable[];

// src: RTTI (constructor of IFormFactory::IFactoryVisitor with nothing to do but install its vtable)
void ConstructIFormFactory_IFactoryVisitor(IFormFactory_IFactoryVisitor* object)
{
    object->vtable = IFormFactory_IFactoryVisitor_vftable;
}
}   // namespace ns_IFormFactory_IFactoryVisitor_dtor

// @f4 0x140151b70  shared/formcomponents/TESForm.cpp:390
namespace ns_IFormFactory_GetFormFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" char bFormFactoriesInitialized;
extern "C" uint64_t pFormFactoriesA[];

extern "C" uint64_t IFormFactory_GetFormFactory(uint8_t aucType)
{
    if (bFormFactoriesInitialized == 0) {
        memset_2(pFormFactoriesA, 0, 0x4F8);
        bFormFactoriesInitialized = 1;
    }
    if (aucType < 0x9F) {
        return pFormFactoriesA[aucType];
    }
    return 0;
}
}   // namespace ns_IFormFactory_GetFormFactory

// @f4 0x140151bd0  shared/formcomponents/TESForm.cpp:401
namespace ns_IFormFactory_RegisterFormFactory {
class IFormFactory;
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t bFormFactoriesInitialized;
extern "C" uint8_t pFormFactoriesA;

extern "C" void IFormFactory_RegisterFormFactory(uint8_t aucType, IFormFactory* apFactory)
{
    if (bFormFactoriesInitialized == 0) {
        memset_2(&pFormFactoriesA, 0, 0x4F8);
        bFormFactoriesInitialized = 1;
    }
    if (aucType < 0x9F) {
        reinterpret_cast<void**>(&pFormFactoriesA)[aucType] = apFactory;
    }
}
}   // namespace ns_IFormFactory_RegisterFormFactory

// @f4 0x140151c30  shared/formcomponents/TESForm.cpp:410

extern bool bFormFactoriesInitialized;              // the table has been cleared once
extern void* pFormFactoriesA[0x9F];       // one entry per form type

// Clears the entry for the form type, clearing the whole table on first use.
void IFormFactory::UnregisterFormFactory(uint8_t formType)
{
    if (!bFormFactoriesInitialized)
    {
        memset(pFormFactoriesA, 0, sizeof(pFormFactoriesA));
        bFormFactoriesInitialized = true;
    }
    if (formType < 0x9F)
        pFormFactoriesA[formType] = 0;
}


// @f4 0x140151c90  shared/formcomponents/TESForm.cpp:415
namespace ns_IFormFactory_VisitFormFactories {
class IFactoryVisitor {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t VisitFactory(uint64_t) = 0;
};

extern uint8_t bFormFactoriesInitialized;
extern unsigned char pFormFactoriesA[];

void IFormFactory_VisitFormFactories(uint64_t arVisitor)
{
    const uint8_t value61 = bFormFactoriesInitialized;
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = static_cast<uint64_t>(1);
        uint32_t loopValue2 = 0;
        uint64_t loopValue3 = reinterpret_cast<uintptr_t>(pFormFactoriesA);
        for (;;) {
            if (static_cast<uint32_t>(loopValue1) != 1) {
                return;
            } else {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(loopValue3);
                if (!(value531 == 0)) {
                    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arVisitor);
                    loopValue1 = value611;
                    const uint64_t callResult671 = reinterpret_cast<IFactoryVisitor*>(arVisitor)->VisitFactory(value531);
                    loopValue1 = callResult671;
                }
                loopValue2 = (loopValue2 + 1);
                loopValue3 = (loopValue3 + 8);
                if (loopValue2 < 0x9f) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace ns_IFormFactory_VisitFormFactories

// @f4 0x140151d00  shared/formcomponents/TESForm.cpp:431
namespace ns_IFormFactory_VisitObjectFactories {
// IFactoryVisitor vtable: VisitFactory is the second slot.
struct IFactoryVisitorVtbl
{
    void (*destructor)(void* visitor);
    int (*VisitFactory)(void* visitor, const void* factory);
};

struct ObjectFactoryVisitor
{
    const IFactoryVisitorVtbl* vftable;
    void* visitor;
};

extern const unsigned char ObjectFactoryVisitor_vftable[];
extern unsigned char bFormFactoriesInitialized;
extern const void* pFormFactoriesA[];

// IFormFactory_VisitObjectFactories - IFormFactory::VisitObjectFactories  // src: PDB 1.10.155
void IFormFactory_VisitObjectFactories(void* arVisitor)
{
    const IFactoryVisitorVtbl* vtable = (const IFactoryVisitorVtbl*)ObjectFactoryVisitor_vftable;
    ObjectFactoryVisitor kvisitor;
    kvisitor.visitor = arVisitor;
    kvisitor.vftable = vtable;

    if (bFormFactoriesInitialized)
    {
        int result = 1;
        const void** factory = pFormFactoriesA;
        for (unsigned int index = 0; index < 0x9F; ++index)
        {
            if (result != 1)
                break;
            const void* current = *factory;
            if (current != nullptr)
            {
                result = vtable->VisitFactory(&kvisitor, current);
                vtable = kvisitor.vftable;
            }
            ++factory;
        }
    }
}
}   // namespace ns_IFormFactory_VisitObjectFactories

// @f4 0x140151d80  shared/formcomponents/TESForm.cpp:437
namespace ns_IFormFactory_FindObjectTypeFactory {
// The visitor walked over the registered object types.  src: RTTI
// (??_7ObjectTypeFinder@?A0x19cde8d0@@6B@)
struct ObjectTypeFinder {
    struct Vtable {
        void* slot0;                                                    // 0x00
        int32_t (*visit)(ObjectTypeFinder* finder, void* object);       // 0x08
    };
    Vtable* vtable;   // 0x00
    int32_t type;     // 0x08
    int32_t pad;      // 0x0c
    void* result;     // 0x10
};

extern "C" unsigned char ObjectTypeFinder_vftable[];
extern unsigned char bFormFactoriesInitialized;
extern void* pFormFactoriesA[0x9f];

// Looks the object type up in the registered type table.  src: reasoned name
void* ObjectType_FindByType(int32_t aeType)
{
    void* result = 0;
    if (aeType < OBJECT_TYPE_INVALID) {
        ObjectTypeFinder kfinder;
        kfinder.vtable = (ObjectTypeFinder::Vtable*)ObjectTypeFinder_vftable;
        kfinder.type = aeType;
        kfinder.result = result;
        if (bFormFactoriesInitialized != 0) {
            int32_t status = 1;
            for (uint32_t i = 0; i < 0x9f; ++i) {
                if (status != 1)
                    break;
                void* object = pFormFactoriesA[i];
                if (object != 0)
                    status = kfinder.vtable->visit(&kfinder, object);
            }
        }
        result = kfinder.result;
    }
    return result;
}
}   // namespace ns_IFormFactory_FindObjectTypeFactory

// @f4 0x140151e10  shared/formcomponents/TESForm.cpp:280
namespace ns_RegisterComponentAccessFunction_ctor {
extern void* pComponentAccessFuncA[]; // a global table indexed by a byte

// Reasoned: registers an entry in the global table; returns the registrar.
struct RegisterComponentAccessFunction
{
    RegisterComponentAccessFunction* RegisterComponentAccessFunction_ctor(uint8_t index, void* entry);
};

RegisterComponentAccessFunction* RegisterComponentAccessFunction::RegisterComponentAccessFunction_ctor(uint8_t aeFormType, void* apfnFunc)
{
    pComponentAccessFuncA[aeFormType] = apfnFunc;
    return this;
}
}   // namespace ns_RegisterComponentAccessFunction_ctor

// @f4 0x140152030  shared/formcomponents/TESForm.cpp:624
void TESForm_dtor(uint8_t *self);

extern uint8_t BaseFormComponent_vftable;
extern uint8_t TESForm_vftable;
extern int TESForm_iTotalFormCount;
extern __declspec(thread) uint32_t etMemContextS;

void TESForm_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;

    *(uint8_t ***)self = (uint8_t **)(&TESForm_vftable);
    w_v1.v = etMemContextS;
    etMemContextS = 0x62;
    ((TESForm *)(self))->RemoveFromDataStructures();
    TESForm_iTotalFormCount = TESForm_iTotalFormCount + -1;
    if (TESForm_iTotalFormCount == 0) {
        TESForm::ReleaseFormDataStructures();
    }
    etMemContextS = w_v1.v;
    *(uint8_t ***)self = (uint8_t **)(&BaseFormComponent_vftable);
    return;
}

// @f4 0x1401520b0  shared/formcomponents/TESForm.cpp:652
namespace ns_TESForm_GetFormTypeName {
class IFormFactory {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetFormName() = 0;
};
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern uint8_t bFormFactoriesInitialized;
extern unsigned char pFormFactoriesA[];
extern unsigned char str_UNKNOWN[];

uint64_t TESForm_GetFormTypeName(uint8_t acFormID)
{
    const uint8_t value101 = bFormFactoriesInitialized;
    if (!(value101 != 0)) {
        memset_2(reinterpret_cast<uintptr_t>(pFormFactoriesA), 0, 0x4f8);
        bFormFactoriesInitialized = 1;
    }
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(acFormID)) >= 0x9f)) {
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(pFormFactoriesA) + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(acFormID)))) * 8));
        if (!(value601 == 0)) {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value601);
            return reinterpret_cast<IFormFactory*>(value601)->GetFormName();
        } else {
            return reinterpret_cast<uintptr_t>(str_UNKNOWN);
        }
    } else {
        return reinterpret_cast<uintptr_t>(str_UNKNOWN);
    }
}
}   // namespace ns_TESForm_GetFormTypeName

// @f4 0x140152130  shared/formcomponents/TESForm.cpp:715
// Does nothing (an empty override or callback).
void TESForm_InitializeData()
{
}

// @f4 0x140152140  shared/formcomponents/TESForm.cpp:720
// Does nothing (an empty override or callback).
void TESForm_InitializeDataComponent()
{
}

// @f4 0x140152220  shared/formcomponents/TESForm.cpp:761
// Does nothing (an empty override or callback).
void TESForm_ClearData()
{
}

// @f4 0x140152230  shared/formcomponents/TESForm.cpp:766
namespace ns_TESForm_ClearDataComponent {
class TESForm;

class TESForm
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID(void*);
};

extern char str_empty[];

void TESForm_ClearDataComponent(TESForm* apThis)
{
	apThis->SetFormEditorID(str_empty);
}
}   // namespace ns_TESForm_ClearDataComponent

// @f4 0x140152250  shared/formcomponents/TESForm.cpp:772
namespace ns_TESForm_ClearDataAllComponents {
// src: PC_PDB_2019 0x140152250

extern char str_empty;
extern uint32_t BGSLocalizedString_QEmptyString_local_static_guard;
extern char BGSLocalizedString_QEmptyString_empty;
extern char atexit_BGSLocalizedString_QEmptyString_empty;

void TESFullName_ClearDataComponent(void* p);
void FormComponentCollection_ctor(void* p);
void FormComponentCollection_InitFormComponentArray(void* p, void* obj);
void FormComponentCollection_ClearDataAllComponents(void* p);
void FormComponentCollection_dtor(void* p);
void BGSLocalizedString_ctor_char(void* p1, void* p2);
void atexit_atonexit(void* p);
void TESFullName_SetSparseFullName(void* obj, void* p);

class TESForm
{
public:
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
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
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID(void* arg);
    void ClearDataAllComponents();

    uint64_t data08;
    uint64_t data10;
    uint16_t data18;
    uint8_t type;
    uint8_t data1b;
    uint8_t data1c;
    uint8_t data1d;
    uint8_t data1e;
    uint8_t data1f;
    uint64_t field20;
};

class FormComponentCollection
{
    uint8_t data[0x170];
};

void TESForm::ClearDataAllComponents()
{
    switch (this->type)
    {
    case 0x3f:
        TESFullName_ClearDataComponent(&this->field20);
    case 0x16:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4b:
    case 0x4c:
    case 0x52:
        this->SetFormEditorID(&str_empty);
        break;
    default:
    {
        FormComponentCollection components;
        FormComponentCollection_ctor(&components);
        FormComponentCollection_InitFormComponentArray(&components, this);
        FormComponentCollection_ClearDataAllComponents(&components);
        FormComponentCollection_dtor(&components);
        break;
    }
    }
    if ((BGSLocalizedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        BGSLocalizedString_ctor_char(&BGSLocalizedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BGSLocalizedString_QEmptyString_empty);
    }
    TESFullName_SetSparseFullName(this, &BGSLocalizedString_QEmptyString_empty);
}
}   // namespace ns_TESForm_ClearDataAllComponents

// @f4 0x140152370  shared/formcomponents/TESForm.cpp:703
namespace ns_TESForm_GetFormComponentFromForm {
class TESForm;
typedef uint32_t (*TESForm_GetFormComponentFromForm_Handler)(void* context, uint32_t value);
extern TESForm_GetFormComponentFromForm_Handler pComponentAccessFuncA[]; // handlers by type

// Reasoned: runs the handler registered for the type, or returns 0.
uint32_t TESForm_GetFormComponentFromForm(TESForm* apForm, uint32_t auiFormType, uint32_t auiComponentType)
{
    TESForm_GetFormComponentFromForm_Handler handler = pComponentAccessFuncA[auiFormType];
    if (handler)
        return handler(apForm, auiComponentType);
    return 0;
}
}   // namespace ns_TESForm_GetFormComponentFromForm

// @f4 0x140152520  shared/formcomponents/TESForm.cpp:4420
class TESValueForm {
public:
    virtual ~TESValueForm() {}
};

class TESHealthForm {
public:
    virtual ~TESHealthForm() {}
};

class TESWeightForm {
public:
    virtual ~TESWeightForm() {}
};

class TESAttackDamageForm {
public:
    virtual ~TESAttackDamageForm() {}
};

int TESForm_GetDataSizeAdded(TESForm* form) {
    TESValueForm* v = dynamic_cast<TESValueForm*>(form);
    TESHealthForm* h = dynamic_cast<TESHealthForm*>(form);
    TESWeightForm* w = dynamic_cast<TESWeightForm*>(form);
    TESAttackDamageForm* a = dynamic_cast<TESAttackDamageForm*>(form);
    int size = 0;
    if (v) size += 4;
    if (h) size += 4;
    if (w) size += 4;
    if (a) size += 2;
    return size;
}

// @f4 0x140152770  shared/formcomponents/TESForm.cpp:5373
namespace ns_TESForm_MakeUniqueEditorID {
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* pString;
};

extern const char* BSstristr_BGSModelMaterialSwap(const char* apString1, const char* apString2) throw();  // BSstristr
extern int BSsprintf_char_uint64(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...) throw();  // BSsprintf

class TESForm
{
public:
    static TESForm* GetFormByEditorID(const BSFixedString& arSearchID) throw();
    static TESForm* GetFormByEditorID(const char* apSearchID) throw() { return GetFormByEditorID(BSFixedString(apSearchID)); }
    static void MakeUniqueEditorID(char* apBuf, unsigned int auiBufSize, bool abIncludeDuplicate, const char* apBaseID, unsigned int auiMinCounterDigits);
};

// src: PC_PDB_2019 0x140152770
void TESForm::MakeUniqueEditorID(char* apBuf, unsigned int auiBufSize, bool abIncludeDuplicate, const char* apBaseID, unsigned int auiMinCounterDigits)
{
    if (!GetFormByEditorID(apBaseID))
        BSsprintf_char_uint64(apBuf, auiBufSize, apBaseID);
    else
    {
        unsigned int uiCounterDigits = auiMinCounterDigits;
        bool bIncludeDuplicate = abIncludeDuplicate;
        if (BSstristr_BGSModelMaterialSwap(apBaseID, "DUPLICATE"))
            bIncludeDuplicate = false;

        char cbaseID[260];
        BSsprintf_char_uint64(cbaseID, sizeof(cbaseID), "%s", apBaseID);

        unsigned int uiCounter = 0;
        unsigned int uiNumberStart = (unsigned int)-1;
        bool bDone = false;
        unsigned int uiLength = (unsigned int)strlen(cbaseID);
        for (unsigned int i = uiLength - 1; !bDone && i != 0; --i)
        {
            if (cbaseID[i] >= '0' && cbaseID[i] <= '9')
                uiNumberStart = i;
            else
            {
                bDone = true;
                if (uiNumberStart < (unsigned int)-1)
                    uiCounterDigits = uiLength - uiNumberStart;
            }
        }

        if (uiNumberStart != (unsigned int)-1)
        {
            char* pNumber = cbaseID + uiNumberStart;
            uiCounter = atoi(pNumber);
            *pNumber = 0;
        }

        char cformat[9];
        if (uiCounterDigits)
        {
            strcpy_s(cformat, "%s%s%0_u");
            cformat[6] = (char)('0' + uiCounterDigits);
        }
        else
            strcpy_s(cformat, "%s%s%u");

        const char* pDuplicate = bIncludeDuplicate ? "DUPLICATE" : "";
        do
        {
            ++uiCounter;
            BSsprintf_char_uint64(apBuf, auiBufSize, cformat, cbaseID, pDuplicate, uiCounter);
        } while (GetFormByEditorID(apBuf));
    }
}
}   // namespace ns_TESForm_MakeUniqueEditorID

// @f4 0x140152950  shared/formcomponents/TESForm.cpp:1838


extern void* pSaveLoadGame;
bool BGSSaveLoadGame_AddChange(void* manager, void* a, int b, void* c);

bool TESForm::AddChange(int b)
{
    void* manager = pSaveLoadGame;
    if (manager != NULL)
    {
        return BGSSaveLoadGame_AddChange(manager, this, b, NULL);
    }
    return false;
}


// @f4 0x140152980  shared/formcomponents/TESForm.cpp:1843
namespace ns_TESForm_ForceChange {
// name: forwards to global manager when registered (no map names)

extern void* pSaveLoadGame;

void BGSSaveLoadGame_AddChange(void* manager, void* arg, uint32_t value, bool flag);

// src: reasoned name (forwards to the manager when one is registered)
void NotifyRegisteredManager(void* arg, uint32_t aiChangeFlags)
{
    void* manager = pSaveLoadGame;
    if (manager) {
        BGSSaveLoadGame_AddChange(manager, arg, aiChangeFlags, true);
    }
}
}   // namespace ns_TESForm_ForceChange

// @f4 0x1401529b0  shared/formcomponents/TESForm.cpp:1853
// Removes change flags from a form: the save-load system's change records drop them, when that system exists.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the global and its function keep their placeholder names.
extern void* pSaveLoadGame;   // the save-load system's change records
void BGSSaveLoadGame_RemoveChange(void* changes, TESForm* form, uint32_t changeFlags);   // drops the form's change flags there


void TESForm::RemoveChange(int changeFlags)
{
    if (pSaveLoadGame)
        BGSSaveLoadGame_RemoveChange(pSaveLoadGame, this, changeFlags);
}

// @f4 0x1401529e0  shared/formcomponents/TESForm.cpp:1864
// Always false (a trivial override).
bool TESForm_FindInFileFast()
{
    return false;
}

// @f4 0x1401529f0  shared/formcomponents/TESForm.cpp:1872
// Always true (a trivial override).
bool TESForm_CheckSaveGame()
{
    return true;
}

// @f4 0x140152a00  shared/formcomponents/TESForm.cpp:1879
namespace ns_TESForm_SaveGame {
struct BGSSaveFormBuffer;
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t capacity);

struct BGSSaveFormBuffer
{
    void* saveContext;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    uint16_t recordChangeFlags;
    uint8_t Header_FormIDIndex_cData3;
    uint8_t formChangeFlags;

    template<class Value>
    void Write(Value value)
    {
        uint32_t end = iBufferPosition + sizeof(Value);
        if (end > iBufferSize)
        {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *reinterpret_cast<Value*>(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
};

class TESFileArray;
struct AlchemyItem
{
    void* vtable;
    TESFileArray* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;

    void TESForm_SaveGame(BGSSaveFormBuffer* buffer) const;
};

void AlchemyItem::TESForm_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    if (apSaveGameBuffer->formChangeFlags & 1)
    {
        apSaveGameBuffer->Write(flags);
        apSaveGameBuffer->Write(loadState);
    }
}
}   // namespace ns_TESForm_SaveGame

// @f4 0x140152a90  shared/formcomponents/TESForm.cpp:1890
namespace ns_TESForm_LoadGame {
struct BGSLoadFormBuffer
{
	void BGSLoadGameBuffer_LoadDataEndian(void* a_data, uint32_t a_size, uint32_t a_elementSize);  // read data

	uint8_t  unk00[0x40];
	uint32_t iChangeFlags;  // 40
};

class TESForm
{
public:
	virtual void Unk00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk05();
	virtual void Unk06();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void SetDelete(uint32_t a_deleted);  // 68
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
	virtual void Unk28();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void Unk32();
	virtual void* Get3D() const;  // 198

	void TESForm_LoadGame(BGSLoadFormBuffer* a_buffer);

	bool IsInitiallyDisabled() const { return ((iFormFlags >> 22) & 1) != 0; }

	uint64_t SourceFiles;      // 08
	uint32_t iFormFlags;  // 10
	uint32_t iFormID;     // 14
	uint16_t sInGameFormFlags;      // 18
};

void TESForm::TESForm_LoadGame(BGSLoadFormBuffer* a_buffer)
{
	if (a_buffer->iChangeFlags & 1) {
		uint32_t itempFormFlags = 0;
		a_buffer->BGSLoadGameBuffer_LoadDataEndian(&itempFormFlags, 4, 4);
		uint16_t lowFlags = 0;
		a_buffer->BGSLoadGameBuffer_LoadDataEndian(&lowFlags, 2, 2);
		sInGameFormFlags = (sInGameFormFlags & 0xFFC0) | (lowFlags & 0x3F);
		if (Get3D()) {
			bool wasDisabled = IsInitiallyDisabled();
			iFormFlags = (iFormFlags & ~0xD12860) | (itempFormFlags & 0xD12860);
			if (wasDisabled && !IsInitiallyDisabled()) {
				iFormFlags |= 0x400000;
				if (Get3D())
					SetDelete(1);
			}
		} else {
			iFormFlags = (iFormFlags & ~0x10860) | (itempFormFlags & 0x10860);
		}
	}
}
}   // namespace ns_TESForm_LoadGame

// @f4 0x140152b90  shared/formcomponents/TESForm.cpp:1923
// Does nothing (an empty override or callback).
void TESForm_InitLoadGame()
{
}

// @f4 0x140152ba0  shared/formcomponents/TESForm.cpp:1929
// Does nothing (an empty override or callback).
void TESForm_FinishLoadGame()
{
}

// @f4 0x140152bb0  shared/formcomponents/TESForm.cpp:1935
// Does nothing (an empty override or callback).
void TESForm_Revert()
{
}

// @f4 0x140152bc0  shared/formcomponents/TESForm.cpp:2213
namespace ns_TESForm_InitItem {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

class TESForm;

struct FormLoader
{
	FormLoader* FormComponentCollection_ctor();  // construct
	void FormComponentCollection_dtor();  // destroy
	void FormComponentCollection_InitFormComponentArray(TESForm* a_form);
	void FormComponentCollection_InitAllComponents(TESForm* a_form);

	uint64_t raw[0x2E];
};

class TESForm
{
public:
	virtual void Unk00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk05();
	virtual void Unk06();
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
	virtual void InitItemImpl();  // B0

	void TESForm_InitItem();

	bool IsInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }

	uint64_t SourceFiles;  // 08
	uint32_t iFormFlags;  // 10
};

void TESForm::TESForm_InitItem()
{
	AllocContext context(0x62);
	if (!IsInitialized()) {
		FormLoader loader;
		loader.FormComponentCollection_ctor();
		loader.FormComponentCollection_InitFormComponentArray(this);
		loader.FormComponentCollection_InitAllComponents(this);
		loader.FormComponentCollection_dtor();
	}
	InitItemImpl();
	iFormFlags |= 8;
	context.Restore();
}
}   // namespace ns_TESForm_InitItem

// @f4 0x140152c60  shared/formcomponents/TESForm.cpp:815
namespace ns_TESForm_GetFormTypeByNumericID {
// TESForm_GetFormTypeByNumericID: 40 bytes.
// Looks the id up through TESForm_GetFormByNumericID; on a hit it returns the byte
// stored at offset 0x1a of the record, and on a miss it defers to
// TESFile_GetTypeForTransientFormID with the same id. The record type is not in the shared
// headers yet, so only the fields this function touches are declared.

struct LookupRecord
{
    void* f00;
    void* f08;
    void* f10;
    unsigned short f18;
    unsigned char field1A;
};

LookupRecord* TESForm_GetFormByNumericID(int id);
unsigned char TESFile_GetTypeForTransientFormID(int id);

unsigned char TESForm_GetFormTypeByNumericID(unsigned int aiSearchID)
{
    LookupRecord* record = TESForm_GetFormByNumericID(aiSearchID);
    if (record != nullptr)
    {
        return record->field1A;
    }
    return TESFile_GetTypeForTransientFormID(aiSearchID);
}
}   // namespace ns_TESForm_GetFormTypeByNumericID

// @f4 0x140152c90  shared/formcomponents/TESForm.cpp:833
// src: PC_PDB_2019 0x140152c90
// Shared/FormComponents/TESForm.cpp
// Looks up a form by its numeric form ID in the global form table.


namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}


struct FormTableEntry
{
    unsigned int key;       // +0x00
    TESForm* pForm;         // +0x08
    FormTableEntry* next;   // +0x10
};

class FormTable
{
public:
    const FormTableEntry* GetAt(const FormTableEntry* apTable, unsigned int aHashValue, unsigned int aKey) const
    {
        const FormTableEntry* pResult = nullptr;
        const FormTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiCount - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

    __forceinline bool GetAtImpl(unsigned int aKey, TESForm*& apValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        const FormTableEntry* pEntry = GetAt(m_pEntries, hash, aKey);
        bool result = pEntry != nullptr;
        if (result)
            apValue = pEntry->pForm;
        return result;
    }

    unsigned int m_unk00;            // +0x00
    unsigned int m_unk04;            // +0x04
    unsigned int m_unk08;            // +0x08
    unsigned int m_uiCount;          // +0x0C
    unsigned int m_unk10;            // +0x10
    unsigned int m_unk14;            // +0x14
    FormTableEntry* m_pSentinel;     // +0x18
    unsigned int m_unk20;            // +0x20
    unsigned int m_unk24;            // +0x24
    FormTableEntry* m_pEntries;      // +0x28
};

extern FormTable* TESForm_pAllForms;
extern BSReadWriteLock TESForm_AllFormsMapLock;

TESForm* TESForm::GetFormByNumericID(unsigned int aiSearchID)
{
    bool found = false;

    TESForm_AllFormsMapLock.LockForRead();

    TESForm* pForm = nullptr;
    FormTable* pTable = TESForm_pAllForms;
    if (pTable)
        found = pTable->GetAtImpl(aiSearchID, pForm);
    if (!found)
        pForm = nullptr;

    TESForm_AllFormsMapLock.UnlockRead();
    return pForm;
}

// @f4 0x140152d40  shared/formcomponents/TESForm.cpp:846
namespace ns_TESForm_GetFormByEditorID_BSFixedString {
class BSReadWriteLock
{
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, uint64_t ullKey, unsigned int auiSeed);
};

struct FormBucket
{
    uint64_t uiKey;
    uint64_t uiValue;
    FormBucket* pNext;
};

struct FormMap
{
    uint8_t aucUnk00[0xc];
    uint32_t uiMask;
    uint8_t aucUnk10[0x8];
    FormBucket* pEnd;
    uint8_t aucUnk20[0x8];
    FormBucket* pBuckets;
};

class TESForm
{
public:
    static TESForm* GetFormByEditorID(BSFixedString const& arSearchID);
};

extern "C" int atexit(void (__cdecl*)());
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" char str_empty;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" FormMap* TESForm_pAllFormsByEditorID;
extern "C" BSReadWriteLock TESForm_AllFormsEditorIDMapLock;

BSFixedString* BSFixedString_ctor_char(BSFixedString* apThis, const char* apText);
void BSFixedString_dtor(BSFixedString* apThis);
const char* BSFixedString_QString(BSFixedString const* apThis);
void BSReadWriteLock_LockForRead(BSReadWriteLock* apThis);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apThis);
void atexit_atonexit(void* apFn);

// src: PC_PDB_2019 0x140152d40
TESForm* TESForm::GetFormByEditorID(BSFixedString const& arSearchID)
{
    uint64_t uiResult = 0;

    if (BSFixedString_QString(&arSearchID))
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }

        if (arSearchID.pData != BSFixedString_QEmptyString_empty.pData)
        {
            if (TESForm_pAllFormsByEditorID)
            {
                BSReadWriteLock_LockForRead(&TESForm_AllFormsEditorIDMapLock);

                const char* pText = BSFixedString_QString(&arSearchID);
                FormMap* pMap = TESForm_pAllFormsByEditorID;
                BSFixedString kKey;
                BSFixedString* pKey = BSFixedString_ctor_char(&kKey, pText);

                unsigned int uiHash;
                BSCRC32::GenerateCRC(uiHash, (uint64_t)pKey->pData, 0);

                FormBucket* pFound = 0;
                FormBucket* pBuckets = pMap->pBuckets;
                if (pBuckets)
                {
                    FormBucket* pBucket = &pBuckets[uiHash & (pMap->uiMask - 1)];
                    if (pBucket && pBucket->pNext)
                    {
                        do
                        {
                            if (pBucket->uiKey == (uint64_t)pKey->pData)
                            {
                                pFound = pBucket;
                                break;
                            }
                            pBucket = pBucket->pNext;
                        } while (pBucket && pBucket != pMap->pEnd);
                    }
                }

                FormBucket* pResult = pFound;
                if (pResult)
                    uiResult = pResult->uiValue;

                BSFixedString_dtor(&kKey);
                BSReadWriteLock_UnlockRead(&TESForm_AllFormsEditorIDMapLock);
            }
        }
    }

    return (TESForm*)uiResult;
}
}   // namespace ns_TESForm_GetFormByEditorID_BSFixedString

// @f4 0x140152e70  shared/formcomponents/TESForm.cpp:859
namespace ns_TESForm_GetFormByEditorID_BSFixedStringCS {

BSFixedString_dtor_* BSFixedString_ctor_BSFixedStringCS(BSFixedString_dtor_* self, const char* string) throw();
void* TESForm_GetFormByEditorID_BSFixedString(BSFixedString_dtor_* name) throw();

// Looks something up by a temporary BSFixedString made from the name.
void* TESForm_GetFormByEditorID_BSFixedStringCS(const char* arSearchID)
{
    BSFixedString_dtor_ temporary;
    void* result = TESForm_GetFormByEditorID_BSFixedString(BSFixedString_ctor_BSFixedStringCS(&temporary, arSearchID));
    return result;
}
}   // namespace ns_TESForm_GetFormByEditorID_BSFixedStringCS

// @f4 0x140152eb0  shared/formcomponents/TESForm.cpp:866
namespace ns_TESForm_GetFormByEditorID_char {
extern "C" void* BSFixedString_ctor_char(void* self, void* arg);
extern "C" void* TESForm_GetFormByEditorID_BSFixedString(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void* TESForm_GetFormByEditorID_char(void* apSearchID)
{
    void* arg;
    void* p = BSFixedString_ctor_char(&arg, apSearchID);
    void* result = TESForm_GetFormByEditorID_BSFixedString(p);
    BSFixedString_dtor(&arg);
    return result;
}
}   // namespace ns_TESForm_GetFormByEditorID_char

// @f4 0x140152ef0  shared/formcomponents/TESForm.cpp:7730
namespace ns_TESForm_ReserveUnloadedFormID {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aData, unsigned int aSeed);
}

class BSReadWriteLock {
public:
    __declspec(noalias) void LockForWrite();
    __declspec(noalias) void UnlockWrite();
    volatile long iWriterThread;
    volatile long iLock;
};

struct BSSetKeyValuePolicyDummy;
struct BSTSetKeyValuePolicy {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class P> struct BSTScatterTableEntry {
    K key;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class P, class H, class A, int N> struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> UIntEntry;
typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<UIntEntry>, 8> UIntTraits;

template <class Traits> class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase {
    friend class BSTScatterTableKernel<Traits>;
public:
    char pad00[0x20];
    UIntEntry* pEntries;
private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
public:
    struct NoOpPreviousValueFunctor {};
    template <class F>
    bool SetAt(UIntEntry* apEntries, unsigned int auiHash, const unsigned int& arKey, const unsigned int& arValue, F& arFunctor);

    void Insert(const unsigned int& key) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor functor;
        while (!SetAt(this->pEntries, hash, key, key, functor)) {
            this->Rehash();
        }
    }
};

class TESForm {
public:
    static void ReserveUnloadedFormID(unsigned int aID);
};

extern BSReadWriteLock ReservedUnloadedFormSetLock;
extern BSTScatterTableKernel<UIntTraits> ReservedUnloadedFormSet_at_8;

// src: PC_PDB_2019 0x140152ef0
void TESForm::ReserveUnloadedFormID(unsigned int aID)
{
    ReservedUnloadedFormSetLock.LockForWrite();
    ReservedUnloadedFormSet_at_8.Insert(aID);
    ReservedUnloadedFormSetLock.UnlockWrite();
}
}   // namespace ns_TESForm_ReserveUnloadedFormID

// @f4 0x140152fb0  shared/formcomponents/TESForm.cpp:7738
namespace ns_TESForm_ReleaseUnloadedFormID {

extern BSReadWriteLock ReservedUnloadedFormSetLock;
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t maxCount);

static inline uint32_t HashKey(uint32_t aID) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aID, 0);
    return hash;
}

struct FormHashEntry {
    uint32_t key;
    uint32_t reserved04;
    FormHashEntry* next;
};

extern FormHashEntry* ReservedUnloadedFormSet_pTable;
extern uint32_t ReservedUnloadedFormSet_uiSize;
extern FormHashEntry* ReservedUnloadedFormSet_pTerminator;
extern uint32_t ReservedUnloadedFormSet_uiFree;

// src: PC_PDB_2019 0x140152fb0
void LocalFn(uint32_t aID) {
    BSReadWriteLock_LockForWrite(&ReservedUnloadedFormSetLock);
    uint32_t hash = HashKey(aID);
    FormHashEntry* table = ReservedUnloadedFormSet_pTable;
    if (table) {
        FormHashEntry* cur = &table[hash & (ReservedUnloadedFormSet_uiSize - 1)];
        if (cur->next) {
            FormHashEntry* sentinel = ReservedUnloadedFormSet_pTerminator;
            FormHashEntry* prev = 0;
            do {
                if (cur->key == aID) {
                    FormHashEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(FormHashEntry), next, sizeof(FormHashEntry));
                        next->next = 0;
                    }
                    ++ReservedUnloadedFormSet_uiFree;
                    BSReadWriteLock_UnlockWrite(&ReservedUnloadedFormSetLock);
                    return;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != sentinel);
            BSReadWriteLock_UnlockWrite(&ReservedUnloadedFormSetLock);
            return;
        }
    }
    BSReadWriteLock_UnlockWrite(&ReservedUnloadedFormSetLock);
}
}   // namespace ns_TESForm_ReleaseUnloadedFormID

// @f4 0x140153120  shared/formcomponents/TESForm.cpp:7755
namespace ns_TESForm_SaveGameUnloadedFormData {

class BGSSaveGameBuffer {
public:
    void SaveFormID(unsigned int auiFormID, unsigned int auiVersion);
    void SaveVariableSizedValue(unsigned int auiValue);
};

template <class Key>
struct BSTSetEntry {
    Key key;
    BSTSetEntry* pNext;
};

template <class Key>
class BSTSet {
public:
    typedef BSTSetEntry<Key> Entry;

    struct const_iterator {
        const Entry* pCur;
        const Entry* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCur != arOther.pCur;
        }
    };

    const_iterator begin() const {
        const_iterator it;
        if (pEntries) {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiSize;
            while ((it.pCur < it.pEnd) ? !it.pCur->pNext : false) {
                ++it.pCur;
            }
        }
        return it;
    }

    const_iterator end() const {
        const_iterator it;
        if (pEntries) {
            it.pCur = pEntries + uiSize;
            it.pEnd = pEntries + uiSize;
        }
        return it;
    }

    uint32_t uiReserved;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocatorContext;
    Entry* pEntries;
};

extern BSReadWriteLock ReservedUnloadedFormSetLock;
extern BSTSet<unsigned int> ReservedUnloadedFormSet_at_8;

struct SaveBufferArg {
    BGSSaveGameBuffer* pBuffer;
};

void TESForm_SaveGameUnloadedFormData(SaveBufferArg apSaveGameBuffer) {
    ReservedUnloadedFormSetLock.LockForRead();
    apSaveGameBuffer.pBuffer->SaveVariableSizedValue(ReservedUnloadedFormSet_at_8.uiSize - ReservedUnloadedFormSet_at_8.uiFreeCount);
    for (BSTSet<unsigned int>::const_iterator it = ReservedUnloadedFormSet_at_8.begin(), e = ReservedUnloadedFormSet_at_8.end(); it != e; ++it)
        apSaveGameBuffer.pBuffer->SaveFormID(it.pCur->key, 0);
    ReservedUnloadedFormSetLock.UnlockRead();
}
}   // namespace ns_TESForm_SaveGameUnloadedFormData

// @f4 0x140153200  shared/formcomponents/TESForm.cpp:7765
namespace ns_TESForm_LoadGameUnloadedFormData {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
}


// src: symbol map (BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy>)
struct FormIDSetEntry
{
    uint32_t key;                   // 00
    FormIDSetEntry* next;           // 08
};

// src: symbol map (BSTSet<uint32_t> scatter table; layout from the code)
struct FormIDSet
{
    void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();           // Rehash (grows the table)

    static uint32_t CalcHash(uint32_t auiKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, auiKey, 0);
        return hash;
    }

    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const FormIDSet& arSet) : m_entry(0), m_end(0)
        {
            if (arSet.m_entries) {
                m_entry = arSet.m_entries;
                m_end = arSet.m_entries + arSet.m_capacity;
            }
            while (arSet.m_entries && m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator(FormIDSetEntry* apEntry, FormIDSetEntry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        uint32_t operator*() const { return m_entry->key; }

        FormIDSetEntry* m_entry;
        FormIDSetEntry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }
    iterator end() const
    {
        FormIDSetEntry* end = 0;
        if (m_entries)
            end = m_entries + m_capacity;
        return iterator(end, end);
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    FormIDSetEntry* GetFreeEntry(FormIDSetEntry* apEntries)
    {
        FormIDSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                FormIDSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            --m_freeCount;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(const uint32_t& arKey)
    {
        const uint32_t hash = CalcHash(arKey);
        for (;;) {
            FormIDSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                FormIDSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    FormIDSetEntry* sentinel = m_sentinel;
                    entry->key = arKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                FormIDSetEntry* iter = entry;
                do {
                    if (iter->key == arKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                FormIDSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    FormIDSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        FormIDSetEntry* next = entry->next;
                        free->key = arKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        FormIDSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(FormIDSetEntry), entry, sizeof(FormIDSetEntry));
                        prev->next = free;
                        FormIDSetEntry* sentinel = m_sentinel;
                        entry->key = arKey;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    FormIDSetEntry* m_sentinel;     // 10
    uint8_t pad18[0x20 - 0x18];
    FormIDSetEntry* m_entries;      // 20
};

extern BSReadWriteLock ReservedUnloadedFormSetLock;   // guards the unloaded form IDs
extern FormIDSet ReservedUnloadedFormSet_at_8;         // form IDs of unloaded forms with save data
extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager

// src: PC_PDB_2019 (layout)
class TESForm
{
public:
    static void LoadGameUnloadedFormData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140153200
void TESForm::LoadGameUnloadedFormData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    ReservedUnloadedFormSetLock.LockForWrite();
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t aID;
        apLoadGameBuffer->LoadFormID(aID);
        ReservedUnloadedFormSet_at_8.Insert(aID);
    }
    ReservedUnloadedFormSetLock.UnlockWrite();

    ReservedUnloadedFormSetLock.LockForRead();
    for (FormIDSet::iterator it = ReservedUnloadedFormSet_at_8.begin(), itEnd = ReservedUnloadedFormSet_at_8.end(); it != itEnd; ++it)
        pSaveLoadGame->ClearFormID(*it);
    ReservedUnloadedFormSetLock.UnlockRead();
}
}   // namespace ns_TESForm_LoadGameUnloadedFormData

// @f4 0x140153460  shared/formcomponents/TESForm.cpp:7787
namespace ns_TESForm_RevertUnloadedFormData {
// TESForm::RevertUnloadedFormData  // src: PDB 1.10.155

extern unsigned char ReservedUnloadedFormSetLock[];        // ReservedUnloadedFormSetLock  // src: PDB 1.10.155
extern unsigned ReservedUnloadedFormSet_uiSize;               // ReservedUnloadedFormSet.uiSize  // src: PDB 1.10.155
extern unsigned ReservedUnloadedFormSet_uiFree;               // ReservedUnloadedFormSet.uiFree  // src: PDB 1.10.155
extern unsigned ReservedUnloadedFormSet_uiLastFree;               // ReservedUnloadedFormSet.uiLastFree  // src: PDB 1.10.155
extern unsigned __int64 ReservedUnloadedFormSet_pTable;       // ReservedUnloadedFormSet.pTable  // src: PDB 1.10.155

extern void BSReadWriteLock_LockForWrite(void* lock);       // BSReadWriteLock::LockForWrite  // src: PDB 1.10.155
extern void BSReadWriteLock_UnlockWrite(void* lock);       // BSReadWriteLock::UnlockWrite  // src: reasoned
extern void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(unsigned int* a, unsigned int* b); // NoOpFunctor  // src: PDB 1.10.155

struct ReservedFormEntry                     // BSTScatterTableEntry<unsigned,unsigned,BSTSetKeyValuePolicy>  // src: PDB 1.10.155
{
    unsigned int Item;
    ReservedFormEntry* pNext;
};

void TESForm_RevertUnloadedFormData(void* /*buffer*/)
{
    BSReadWriteLock_LockForWrite(ReservedUnloadedFormSetLock);

    ReservedFormEntry* pTable = reinterpret_cast<ReservedFormEntry*>(ReservedUnloadedFormSet_pTable);
    if (pTable != nullptr)
    {
        unsigned int remaining = ReservedUnloadedFormSet_uiSize;
        while (remaining--)
        {
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(&pTable->Item, &pTable->Item);
                pTable->pNext = nullptr;
            }
            ++pTable;
        }
    }
    else
    {
        ReservedUnloadedFormSet_uiSize = 0;
    }

    ReservedUnloadedFormSet_uiFree = ReservedUnloadedFormSet_uiSize;
    ReservedUnloadedFormSet_uiLastFree = ReservedUnloadedFormSet_uiSize;
    BSReadWriteLock_UnlockWrite(ReservedUnloadedFormSetLock);
}
}   // namespace ns_TESForm_RevertUnloadedFormData

// @f4 0x140153500  shared/formcomponents/TESForm.cpp:879
namespace ns_TESForm_GetFormByString {
class TESForm;
class TESFile;
class TESDataHandler;

// Temporary scrap-heap allocation released by hand.
struct AutoScrapBuffer
{
    void* data;
};

struct BSFixedString
{
    const char* data;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

AutoScrapBuffer* MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
bool BSStringUtilities_FindStrippedEnds(const char* text, size_t* start, size_t* end);
bool BSStringUtilities_IsWhitespaceString(const char* text);
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
TESFile* TESDataHandler_GetListFile(TESDataHandler* handler, const char* name);
bool TESFile_IsCompiledFile(TESFile* file);
void TESFile_AdjustFormIDFileIndex(TESFile* file, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
TESForm* TESForm_GetFormByEditorID_BSFixedString(const BSFixedString* editorID);

// Looks up a form from text: first as an editor ID, otherwise as a hexadecimal form ID, optionally preceded by a
// file name and the separator (the form ID is then adjusted for that file).
TESForm* TESForm_GetFormByString(const char* text, char acDelimiter)
{
    if (text) {
        uint32_t size = static_cast<uint32_t>(strlen(text)) + 1;
        AutoScrapBuffer kstrBuffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&kstrBuffer, size, 8);
        char* copy = static_cast<char*>(kstrBuffer.data);
        strcpy_s(copy, size, text);

        char* split = strchr(copy, acDelimiter);
        char* fileName = 0;
        char* name = copy;
        if (split) {
            *split = 0;
            fileName = copy;
            name = split + 1;
        }

        size_t uistringStart;
        size_t uistringEnd;
        if (BSStringUtilities_FindStrippedEnds(name, &uistringStart, &uistringEnd)) {
            name[uistringEnd + 1] = 0;
            name += uistringStart;
        }

        TESForm* form;
        {
            BSFixedString editorID;
            form = TESForm_GetFormByEditorID_BSFixedString(BSFixedString_ctor_char(&editorID, name));
            BSFixedString_dtor(&editorID);
        }
        if (!form) {
            char* pend = 0;
            uint32_t formID = strtoul(name, &pend, 16);
            if (formID && BSStringUtilities_IsWhitespaceString(pend)) {
                bool valid = true;
                if (fileName) {
                    if (BSStringUtilities_FindStrippedEnds(fileName, &uistringStart, &uistringEnd)) {
                        fileName[uistringEnd + 1] = 0;
                        fileName += uistringStart;
                    }
                    TESFile* file = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, fileName);
                    if (file && TESFile_IsCompiledFile(file)) {
                        TESFile_AdjustFormIDFileIndex(file, &formID);
                    } else {
                        valid = false;
                    }
                }
                if (valid) {
                    form = TESForm_GetFormByNumericID(formID);
                }
            }
        }

        MemoryManager_AutoScrapBuffer_dtor(&kstrBuffer);
        return form;
    }
    return 0;
}
}   // namespace ns_TESForm_GetFormByString

// @f4 0x140153690  shared/formcomponents/TESForm.cpp:2094
namespace ns_TESForm_GetFile {
class TESFile;

// The files a form comes from.  src: modding community (CommonLibF4 TESFileArray)
struct TESFileArray {
    TESFile*& operator[](uint32_t index) { return data[index]; }

    TESFile** data;
    uint32_t size;
};

// A form: the files it comes from at 0x8.  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    TESFile* GetFile(int32_t index);

    void* vtable;
    TESFileArray* sourceFiles;
};

// One of the files that define or change the form; an index out of range gives the last one.  src: modding community (CommonLibF4 + Address Library)
TESFile* TESForm::GetFile(int32_t aiIndex)
{
    TESFileArray* files = sourceFiles;
    if (files) {
        int32_t count = files->size;
        if (count > 0) {
            if (aiIndex < 0 || aiIndex >= count) {
                aiIndex = count - 1;
            }
            return (*files)[aiIndex];
        }
    }
    return 0;
}
}   // namespace ns_TESForm_GetFile

// @f4 0x1401536c0  shared/formcomponents/TESForm.cpp:2105
// name: TESForm vtable slot 23 (12 form classes); last entry of the file array at +8

struct PointerArray {
    void** data;
    int32_t size;
};

struct PointerArrayHolder {
    void* unknown0;
    PointerArray* array;
};

// src: reasoned name (returns the last element of the holder's array, or null when empty)
void* TESForm_GetLastSourceFile(PointerArrayHolder* holder)
{
    PointerArray* array = holder->array;
    if (array && array->size > 0) {
        uint32_t index = static_cast<uint32_t>(array->size) - 1;
        void** data = array->data;
        return data[index];
    }
    return nullptr;
}

// @f4 0x1401536f0  shared/formcomponents/TESForm.cpp:2112
void TESFileContainer_GetMaster(unsigned __int64, unsigned int);

void TESForm_GetOwnerMaster(unsigned __int64 auiArg0)
{
	TESFileContainer_GetMaster(auiArg0 + 8, 0);
}

// @f4 0x1401537f0  shared/formcomponents/TESForm.cpp:4554
namespace ns_TESForm_GetFormTypeFromFormString {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0x14];
};

extern Entry formEnumString_0_iFormString[];
extern Entry ppStaggerMagnitudeNames_2[];
extern uint32_t lasttype;
extern uint32_t ilastformstring;

uint32_t TESForm_GetFormTypeFromFormString(uint32_t aiFormString)
{
    if (aiFormString == ilastformstring)
        return lasttype;

    uint32_t index = 0;
    Entry* entry = formEnumString_0_iFormString;
    int64_t end = (int64_t)ppStaggerMagnitudeNames_2;
    do
    {
        if (entry->value == aiFormString)
        {
            lasttype = index;
            ilastformstring = aiFormString;
            return index;
        }
        ++entry;
        ++index;
    }
    while ((int64_t)entry < end);
    return NO_FORM;
}
}   // namespace ns_TESForm_GetFormTypeFromFormString

// @f4 0x140153840  shared/formcomponents/TESForm.cpp:4587
namespace ns_TESForm_GetFormTypeFromString {
struct Entry
{
    char* name;
    uint8_t unknown008[0x10];
};

extern Entry formEnumString_0_pFormString[];

uint32_t TESForm_GetFormTypeFromString(const char* apFormTypeString)
{
    uint32_t result = 0;
    if (apFormTypeString != 0)
    {
        uint32_t index = 0;
        Entry* entry = formEnumString_0_pFormString;
        while (index < 0x9f && result == 0)
        {
            if (_stricmp(apFormTypeString, entry->name) == 0)
                result = index;
            ++index;
            ++entry;
        }
    }
    return result;
}
}   // namespace ns_TESForm_GetFormTypeFromString

// @f4 0x1401538c0  shared/formcomponents/TESForm.cpp:4599
// TESForm::ChunkIDToString  // src: PDB 1.10.155
// Writes the four bytes of a chunk id into a buffer as text, NUL terminated at [4].
void TESForm_ChunkIDToString(int aeID, char *apBuffer, unsigned int uiBufSize)
{
    if (apBuffer && uiBufSize >= 5) {
        apBuffer[0] = (char)aeID;
        apBuffer[4] = 0;
        apBuffer[1] = (char)(aeID >> 8);
        apBuffer[2] = (char)(aeID >> 16);
        apBuffer[3] = (char)((unsigned int)aeID >> 24);
    }
}

// @f4 0x1401538f0  shared/formcomponents/TESForm.cpp:4616
namespace ns_TESForm_GetFormDetailedString {
struct ShaderDescriptionEntry {
    const char* name;
    char reserved[16];
};

struct TESEffectShader {
    char base[0x14];
    unsigned int formId;
    char reserved[2];
    unsigned char descriptionIndex;
};

extern const ShaderDescriptionEntry formEnumString_0_pFormString[];
extern const char str_s_Form_s_08X[];
extern const char str_empty[];

int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);

void TESForm_GetFormDetailedString(const TESEffectShader* shader, char* apDest, unsigned int auiSize) {
    BSsprintf_char_uint64(apDest, auiSize, str_s_Form_s_08X,
        formEnumString_0_pFormString[shader->descriptionIndex].name, str_empty, shader->formId);
}
}   // namespace ns_TESForm_GetFormDetailedString

// @f4 0x140153940  shared/formcomponents/TESForm.cpp:1009
namespace ns_TESForm_RemoveFromDataStructures {
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext {
    uint32_t context;
};

extern BSReadWriteLock TESForm_AllFormsMapLock;
extern BSReadWriteLock TESForm_AllFormsEditorIDMapLock;
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

struct TESForm;

struct FormMapEntry {
    uint32_t key;
    TESForm* value;
    FormMapEntry* next;
};

struct FormMapIterator {
    FormMapEntry* entry;
    FormMapIterator(FormMapEntry* e) : entry(e) {}
};

// Receives the value of a removed entry.
struct RemovedValue {
    TESForm** value;
};

struct FormScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    FormMapEntry* sentinel;
    uint64_t unk18;
    FormMapEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(FormMapEntry* table, uint32_t hash, const uint32_t& key, const RemovedValue& removed);

    FormMapIterator Find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        FormMapEntry* found = 0;
        if (entries) {
            FormMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return FormMapIterator(found);
    }

    bool Remove(const uint32_t& key, TESForm*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        RemovedValue out = { &value };
        return BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(entries, hash, key, out);
    }
};

struct FormMap {
    uint64_t unk00;
    FormScatterTable table;

    bool GetAt(const uint32_t& key, TESForm*& value)
    {
        FormMapIterator it = table.Find(key);
        bool found = it.entry != 0;
        if (found) {
            value = it.entry->value;
        }
        return found;
    }
};

extern FormMap* TESForm_pAllForms;

struct FormListeners {
    void BGSSaveLoadGame_RemoveChanges(TESForm* form);
};
extern FormListeners* pSaveLoadGame;

struct FormIDListeners {
    void TESDataHandler_RemoveIDFromDataHandler(uint32_t formID);
};
extern FormIDListeners* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct TESForm {
    const void* const* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;

    bool IsFlagBit14Set() const { return (formFlags >> 14) & 1; }

    void TESForm_RemoveFromDataStructures();
};

void TESForm::TESForm_RemoveFromDataStructures()
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x56;
    if (!IsFlagBit14Set() && TESForm_pAllForms) {
        TESForm* pscrtch = 0;
        bool removed = false;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsMapLock);
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm* existing = 0;
        TESForm_pAllForms->GetAt(formID, existing);
        if (!existing || existing == this) {
            TESForm_pAllForms->table.Remove(formID, pscrtch);
            removed = true;
        }
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsMapLock);
        if (removed) {
            if (pSaveLoadGame) {
                pSaveLoadGame->BGSSaveLoadGame_RemoveChanges(this);
            }
            if (BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_RemoveIDFromDataHandler(formID);
            }
        }
    }
    etMemContextS = saved.context;
}
}   // namespace ns_TESForm_RemoveFromDataStructures

// @f4 0x140153ae0  shared/formcomponents/TESForm.cpp:1578
namespace ns_TESForm_SetNeedToChangeProcess {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetNeedToChangeProcess(bool enabled);
};

void TESForm::SetNeedToChangeProcess(bool abChange)
{
    if (abChange)
        formFlags |= 0x20000u;
    else
        formFlags &= ~0x20000u;
}
}   // namespace ns_TESForm_SetNeedToChangeProcess

// @f4 0x140153b00  shared/formcomponents/TESForm.cpp:1499
namespace ns_TESForm_SetHasSpokenFlag {
struct TESForm
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk05();
    virtual void unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void Update(int now); // slot 13

    void TESForm_SetHasSpokenFlag(bool value); // set flag bit 6

    uint8_t  pad08[8];
    uint32_t iFormFlags; // 0x10
};

void TESForm::TESForm_SetHasSpokenFlag(bool abSpoke)
{
    uint32_t f = iFormFlags;
    if (((uint8_t)(f >> 6) & 1) != abSpoke)
    {
        if (abSpoke)
        {
            iFormFlags = f | 0x40;
        }
        else
        {
            iFormFlags = f & ~0x40;
        }
        Update(1);
    }
}
}   // namespace ns_TESForm_SetHasSpokenFlag

// @f4 0x140153b50  shared/formcomponents/TESForm.cpp:1555
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace ns_TESForm_SetHavokDeath {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
public:
    void SetHavokDeath(bool enabled);
};
#endif

void TESForm::SetHavokDeath(bool abDeath)
{
    const uint32_t mask = 1u << 16;
    if (hasFlag(mask) != abDeath) {
        if (abDeath) {
            formFlags |= mask;
        } else {
            formFlags &= ~mask;
        }
        AddChange(1);
    }
}
}   // namespace ns_TESForm_SetHavokDeath
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x140153ba0  shared/formcomponents/TESForm.cpp:1655
namespace ns_TESForm_SetInPlaceableWater {
struct TESForm
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk05();
    virtual void unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void Update(int now); // slot 13

    void TESForm_SetInPlaceableWater(bool value); // set flag bit 6

    uint8_t  pad08[8];
    uint32_t iFormFlags; // 0x10
};

void TESForm::TESForm_SetInPlaceableWater(bool abVal)
{
    uint32_t f = iFormFlags;
    if (((uint8_t)(f >> 6) & 1) != abVal)
    {
        if (abVal)
        {
            iFormFlags = f | 0x40;
        }
        else
        {
            iFormFlags = f & ~0x40;
        }
        Update(1);
    }
}
}   // namespace ns_TESForm_SetInPlaceableWater

// @f4 0x140153bf0  shared/formcomponents/TESForm.cpp:1629
struct Record {
    void* unk00;
    void* unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t type;
};

bool TESForm_GetHiResFirstPerson(Record* record)
{
    bool result = false;
    uint32_t type = record->type;
    if (type == 0x2b || type == 0x69)
        result = (record->flags >> 30) & 1;
    return result;
}

// @f4 0x140153c10  shared/formcomponents/TESForm.cpp:1646
namespace ns_TESForm_SetOnLocalMap {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class AlchemyItem : public TESForm {
public:
    void TESForm_SetOnLocalMap(bool enabled);
};

// src: RTTI for AlchemyItem, virtual slot 38; the enabled state clears the inhibiting record flag.
void AlchemyItem::TESForm_SetOnLocalMap(bool abVal)
{
    if (abVal)
        formFlags &= ~0x200u;
    else
        formFlags |= 0x200u;
}
}   // namespace ns_TESForm_SetOnLocalMap

// @f4 0x140153c30  shared/formcomponents/TESForm.cpp:1667
bool TESForm_CanBeOnLocalMap(int32_t type)
{
    switch (type) {
    case 27:
    case 28:
    case 36:
    case 37:
    case 38:
    case 40:
        return true;
    default:
        return false;
    }
}

// @f4 0x140153c60  shared/formcomponents/TESForm.cpp:1424
namespace ns_TESForm_SetFormRetainsID {
struct TESForm
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk05();
    virtual void unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void Changed(uint32_t flags); // slot 13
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
    virtual void unk32();
    virtual void* GetData(); // slot 51

    void TESForm_SetFormRetainsID(bool value);

    uint8_t  pad08[8];
    uint32_t iFormFlags; // 0x10, bit 22
};

// Sets or clears flag bit 22 and, when it changes and the form has data, reports the change.
void TESForm::TESForm_SetFormRetainsID(bool aVal)
{
    uint32_t f = iFormFlags;
    if (static_cast<bool>((f >> 22) & 1) != aVal)
    {
        if (aVal)
        {
            f |= 1 << 22;
        }
        else
        {
            f &= ~(1u << 22);
        }
        iFormFlags = f;
        if (GetData())
        {
            Changed(1);
        }
    }
}
}   // namespace ns_TESForm_SetFormRetainsID

// @f4 0x140153cc0  shared/formcomponents/TESForm.cpp:1690
namespace ns_TESForm_IsCreated {
struct TESForm
{
	char pad00[0x14];
	unsigned int iFormID;
    void IsCreated();
};
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_IsFormIDCreated(void* apThis, unsigned int auiID);

void TESForm::IsCreated()
{
	TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, iFormID);
}
}   // namespace ns_TESForm_IsCreated

// @f4 0x140153ce0  shared/formcomponents/TESForm.cpp:1300
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x10;
    } else {
        fields[4] &= ~0x10;
    }
}

// @f4 0x140153d00  shared/formcomponents/TESForm.cpp:1292
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x1;
    } else {
        fields[4] &= ~0x1;
    }
}

// @f4 0x140153d20  shared/formcomponents/TESForm.cpp:1309
namespace ns_TESForm_SetDelete {
// Marks a form deleted or not; when that changes, the form records a change of its form flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type; formFlags, the change type and the flag test after CommonLibF4
// TESForms.h, slots no allowed source names by their offset.
// src: RTTI (TESForm)
class TESForm
{
public:
    enum
    {
        kDeleted = 1u << 5,
        kFormFlagsChange = 1u << 0   // CHANGE_TYPE::kFormFlags
    };

    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual bool AddChange(uint32_t changeFlags);   // src: CommonLibF4 TESForms.h, slot 0x0D

    void SetDelete(bool deleted);   // SetDelete (src: CommonLibF4 TESForms.h, slot 0x28)

    unsigned char unknown008[0x8];
    uint32_t formFlags;
};

void TESForm::SetDelete(bool abDeleted)
{
    uint32_t flags = formFlags;
    bool wasDeleted = (flags >> 5) & 1;
    if (wasDeleted != abDeleted)
    {
        formFlags = abDeleted ? (flags | kDeleted) : (flags & ~kDeleted);
        AddChange(kFormFlagsChange);
    }
}
}   // namespace ns_TESForm_SetDelete

// @f4 0x140153d70  shared/formcomponents/TESForm.cpp:1804
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x8;
    } else {
        fields[4] &= ~0x8;
    }
}

// @f4 0x140153d90  shared/formcomponents/TESForm.cpp:1452
namespace ns_TESForm_SetAltered {
// src: RTTI (TESForm); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void SetAltered(bool altered);

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 10
};

void TESForm::SetAltered(bool abAltered)
{
    MemoryContextScope scope(0x56);
    if (abAltered)
        formFlags |= 2;
    else
        formFlags &= ~2u;
}
}   // namespace ns_TESForm_SetAltered

// @f4 0x140153de0  shared/formcomponents/TESForm.cpp:1354
namespace ns_TESForm_SetIgnore {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetIgnore(bool enabled);
};

void TESForm::SetIgnore(bool abIgnore)
{
    if (abIgnore)
        formFlags |= 0x1000u;
    else
        formFlags &= ~0x1000u;
}
}   // namespace ns_TESForm_SetIgnore

// @f4 0x140153e00  shared/formcomponents/TESForm.cpp:1515
class FlaggedObject
{
public:
    virtual ~FlaggedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D(uint32_t changed);

    uint64_t unk08;
    uint32_t flags;

    bool IsEnabled() const
    {
        return ((flags >> 6) & 1) != 0;
    }

    void TESForm_SetKnownFlag(bool enable);
};

// Sets or clears flag bit 6 and notifies the object when the value changes.
void FlaggedObject::TESForm_SetKnownFlag(bool enable)
{
    if (IsEnabled() != enable)
    {
        if (enable)
            flags |= 0x40;
        else
            flags &= ~0x40;
        Unk0D(1);
    }
}

// @f4 0x140153e50  shared/formcomponents/TESForm.cpp:1531
namespace ns_TESForm_SetUnlockedFlag {
// src: reasoned name. Sets or clears a bit flag and notifies through a virtual method.
struct TESForm
{
    void** vtbl;          // 0x00
    uint8_t pad[0x8];     // 0x08
    uint32_t iFormFlags;       // 0x10
    void SetUnlockedFlag(bool enable);
};

void TESForm::SetUnlockedFlag(bool abUnlocked)
{
    uint32_t f = iFormFlags;
    bool current = (f >> 16) & 1;
    if (current == abUnlocked)
        return;
    if (abUnlocked)
        f |= (1u << 16);
    else
        f &= ~(1u << 16);
    iFormFlags = f;
    ((void(*)(TESForm*, int))vtbl[13])(this, 1);
}
}   // namespace ns_TESForm_SetUnlockedFlag

// @f4 0x140153ea0  shared/formcomponents/TESForm.cpp:1547
namespace ns_TESForm_SetTreatAsPowerFlag {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetTreatAsPowerFlag(bool enabled);
};

void TESForm::SetTreatAsPowerFlag(bool abPower)
{
    if (abPower)
        formFlags |= 0x80u;
    else
        formFlags &= ~0x80u;
}
}   // namespace ns_TESForm_SetTreatAsPowerFlag

// @f4 0x140153ec0  shared/formcomponents/TESForm.cpp:1570
namespace ns_TESForm_SetRandomAnim {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetRandomAnim(bool enabled);
};

void TESForm::SetRandomAnim(bool abVal)
{
    if (abVal)
        formFlags |= 0x10000u;
    else
        formFlags &= ~0x10000u;
}
}   // namespace ns_TESForm_SetRandomAnim

// @f4 0x140153ee0  shared/formcomponents/TESForm.cpp:1772
namespace ns_TESForm_SetFireOff {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetFireOff(bool enabled);
};

void TESForm::SetFireOff(bool abVal)
{
    if (abVal)
        formFlags |= 0x80u;
    else
        formFlags &= ~0x80u;
}
}   // namespace ns_TESForm_SetFireOff

// @f4 0x140153f00  shared/formcomponents/TESForm.cpp:1279
namespace ns_TESForm_SetTemporary {
class TESForm;

extern TESDataHandler* pSaveLoadGame;

void TESForm_RemoveFromDataStructures(TESForm* form);
void BGSSaveLoadGame_RemoveChanges(TESDataHandler* handler, TESForm* form);

// A form: its flags at 0x10 (0x4000: temporary).  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    void SetTemporary();

    char unk00[0x10];
    uint32_t formFlags;
};

// Marks the form as temporary (not saved) and tells the shared handler about it, if there is one.  src: modding community (CommonLibF4 + Address Library)
void TESForm::SetTemporary()
{
    TESForm_RemoveFromDataStructures(this);
    if (pSaveLoadGame) {
        BGSSaveLoadGame_RemoveChanges(pSaveLoadGame, this);
    }
    formFlags |= 0x4000;
}
}   // namespace ns_TESForm_SetTemporary

// @f4 0x140153f80  shared/formcomponents/TESForm.cpp:1593
namespace ns_TESForm_SetIgnoreFriendlyHits {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetIgnoreFriendlyHits(bool enabled);
};

void TESForm::SetIgnoreFriendlyHits(bool abIgnoreFriendlyHits)
{
    if (abIgnoreFriendlyHits)
        formFlags |= 0x100000u;
    else
        formFlags &= ~0x100000u;
}
}   // namespace ns_TESForm_SetIgnoreFriendlyHits

// @f4 0x140153fa0  shared/formcomponents/TESForm.cpp:1601
namespace ns_TESForm_SetObstacle {
class TESFileArray;
struct TESForm
{
    virtual ~TESForm();
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    void SetObstacle(bool enabled);
};

void TESForm::SetObstacle(bool abObstacle)
{
    const uint32_t mask = 1u << 25;
    if (abObstacle)
        formFlags |= mask;
    else
        formFlags &= ~mask;
}
}   // namespace ns_TESForm_SetObstacle

// @f4 0x140153fc0  shared/formcomponents/TESForm.cpp:1756
namespace ns_TESForm_SetNoAIAcquire {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetNoAIAcquire(bool enabled);
};

void TESForm::SetNoAIAcquire(bool abNoAcquire)
{
    if (abNoAcquire)
        formFlags |= 0x2000000u;
    else
        formFlags &= ~0x2000000u;
}
}   // namespace ns_TESForm_SetNoAIAcquire

// @f4 0x140153fe0  shared/formcomponents/TESForm.cpp:1780
namespace ns_TESForm_SetReflectedByAutoWater {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetReflectedByAutoWater(bool enabled);
};

void TESForm::SetReflectedByAutoWater(bool abVal)
{
    if (abVal)
        formFlags |= 0x10000000u;
    else
        formFlags &= ~0x10000000u;
}
}   // namespace ns_TESForm_SetReflectedByAutoWater

// @f4 0x140154000  shared/formcomponents/TESForm.cpp:1788
namespace ns_TESForm_SetLockMultiBound {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetLockMultiBound(bool enabled);
};

void TESForm::SetLockMultiBound(bool abVal)
{
    if (abVal)
        formFlags |= 0x80000000u;
    else
        formFlags &= ~0x80000000u;
}
}   // namespace ns_TESForm_SetLockMultiBound

// @f4 0x140154020  shared/formcomponents/TESForm.cpp:1796
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask40(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x40;
    } else {
        fields[4] &= ~0x40;
    }
}

// @f4 0x140154040  shared/formcomponents/TESForm.cpp:1608
namespace ns_TESForm_SetChildCanUse {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetChildCanUse(bool enabled);
};

void TESForm::SetChildCanUse(bool abChild)
{
    if (abChild)
        formFlags |= 0x20000000u;
    else
        formFlags &= ~0x20000000u;
}
}   // namespace ns_TESForm_SetChildCanUse

// @f4 0x140154060  shared/formcomponents/TESForm.cpp:1616
namespace ns_TESForm_SetPersistentFlag {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetPersistentFlag(bool enabled);
};

void TESForm::SetPersistentFlag(bool abValue)
{
    if (abValue)
        formFlags |= 0x400u;
    else
        formFlags &= ~0x400u;
}
}   // namespace ns_TESForm_SetPersistentFlag

// @f4 0x140154080  shared/formcomponents/TESForm.cpp:1812
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace ns_TESForm_SetDisabled {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;


class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
public:
    void SetDisabled(bool enabled);
};
#endif

void TESForm::SetDisabled(bool abDisabled)
{
    const uint32_t mask = 1u << 11;
    if (hasFlag(mask) != abDisabled) {
        if (abDisabled) {
            formFlags |= mask;
        } else {
            formFlags &= ~mask;
        }
        AddChange(1);
    }
}
}   // namespace ns_TESForm_SetDisabled
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x1401540d0  shared/formcomponents/TESForm.cpp:1364
namespace ns_TESForm_SetEmpty {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetEmpty(bool enabled);
};

void TESForm::SetEmpty(bool abEmpty)
{
    if (abEmpty)
        formFlags |= 0x2000u;
    else
        formFlags &= ~0x2000u;
}
}   // namespace ns_TESForm_SetEmpty

// @f4 0x1401540f0  shared/formcomponents/TESForm.cpp:1376
namespace ns_TESForm_SetResetDestruct {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetResetDestruct(bool enabled);
};

void TESForm::SetResetDestruct(bool abVal)
{
    if (abVal)
        formFlags |= 0x2000u;
    else
        formFlags &= ~0x2000u;
}
}   // namespace ns_TESForm_SetResetDestruct

// @f4 0x140154110  shared/formcomponents/TESForm.cpp:1388
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace ns_TESForm_SetDestroyed {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;


class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
public:
    void SetDestroyed(bool enabled);
};
#endif

void TESForm::SetDestroyed(bool abVal)
{
    const uint32_t mask = 1u << 23;
    if (hasFlag(mask) != abVal) {
        if (abVal) {
            formFlags |= mask;
        } else {
            formFlags &= ~mask;
        }
        AddChange(1);
    }
}
}   // namespace ns_TESForm_SetDestroyed
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x140154160  shared/formcomponents/TESForm.cpp:1401
namespace ns_TESForm_SetDestructible {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetDestructible(bool enabled);
};

void TESForm::SetDestructible(bool abVal)
{
    if (abVal)
        formFlags |= 0x1000000u;
    else
        formFlags &= ~0x1000000u;
}
}   // namespace ns_TESForm_SetDestructible

// @f4 0x140154180  shared/formcomponents/TESForm.cpp:1409
class FlagOwner
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Refresh(int32_t mode);

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unkBits00 : 26;
    uint32_t unkBit26 : 1;
    uint32_t unkBits27 : 5;
};

// Sets or clears flag bit 26 and refreshes the object when the value changes.
void TESForm_SetVATSTargetOverride(FlagOwner* owner, bool state)
{
    bool current = owner->unkBit26;
    if (current != state)
    {
        if (state)
            owner->unkBit26 = 1;
        else
            owner->unkBit26 = 0;
        owner->Refresh(1);
    }
}

// @f4 0x1401541d0  shared/formcomponents/TESForm.cpp:1444
namespace ns_TESForm_SetHasResults {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
public:
    void SetHasResults(bool enabled);
};

void TESForm::SetHasResults(bool abHasResults)
{
    if (abHasResults)
        formFlags |= 0x2000u;
    else
        formFlags &= ~0x2000u;
}
}   // namespace ns_TESForm_SetHasResults

// @f4 0x1401541f0  shared/formcomponents/TESForm.cpp:1827
// Answers whether the value lies in the accepted window: one through 2047 inclusive.
// Zero is not accepted, and neither is anything above the last accepted value, so the
// window is written with both of its real bounds rather than as a pair of exclusions.
bool TESForm_IsDefaultForm_uint(unsigned int value)
{
    if (value >= 1 && value <= 2047)
    {
        return true;
    }

    return false;
}

// @f4 0x140154210  shared/formcomponents/TESForm.cpp:2086
// Reasoned: whether the id at 0x14 is in 1..2047.
struct TESForm_IsDefaultForm_Object
{
    bool TESForm_IsDefaultForm() const;

    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

bool TESForm_IsDefaultForm_Object::TESForm_IsDefaultForm() const
{
    return id - 1 <= 0x7FE ? true : false;
}

// @f4 0x1401544d0  shared/formcomponents/TESForm.cpp:2079
namespace ns_TESForm_LoadSoundTagComponent {
class TESForm;

class TESForm
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual unsigned __int64 GetSoundTagComponent();
public:
    void LoadSoundTagComponent(unsigned __int64 auiArg1);
};

void BGSSoundTagComponent_Load(unsigned __int64, unsigned __int64);

void TESForm::LoadSoundTagComponent(unsigned __int64 apFile)
{
	unsigned __int64 r0 = GetSoundTagComponent();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSSoundTagComponent_Load(v0, apFile);
	return;
	}
}
}   // namespace ns_TESForm_LoadSoundTagComponent

// @f4 0x140154520  shared/formcomponents/TESForm.cpp:2175
// src: reasoned name

void* TESFile_LoadForm(void*, void*);

void* TESForm_LoadForm(char* rcx, char* rdx)
{
    return TESFile_LoadForm(rdx, rcx);
}

// @f4 0x140154540  shared/formcomponents/TESForm.cpp:2237
// Does nothing (an empty override or callback).
void TESForm_Copy()
{
}

// @f4 0x140154610  shared/formcomponents/TESForm.cpp:2256
namespace ns_TESForm_CopyAllComponents {
void FormComponentCollection_ctor(uint64_t);
void FormComponentCollection_InitFormComponentArray(uint64_t, uint64_t);
void FormComponentCollection_CopyAllComponents(uint64_t, uint64_t);
void FormComponentCollection_dtor(uint64_t);

void TESForm_CopyAllComponents(uint64_t self,uint64_t apCopy)

{
  uint8_t copyComponents [368];
  uint8_t components [368];

  FormComponentCollection_ctor((uint64_t)(components));
  FormComponentCollection_ctor((uint64_t)(copyComponents));
  FormComponentCollection_InitFormComponentArray((uint64_t)(components),(uint64_t)(self));
  FormComponentCollection_InitFormComponentArray((uint64_t)(copyComponents),(uint64_t)(apCopy));
  FormComponentCollection_CopyAllComponents((uint64_t)(components),(uint64_t)(copyComponents));
  FormComponentCollection_dtor((uint64_t)(copyComponents));
  FormComponentCollection_dtor((uint64_t)(components));
  return;
}
}   // namespace ns_TESForm_CopyAllComponents

// @f4 0x1401546a0  shared/formcomponents/TESForm.cpp:2267
namespace ns_TESForm_InitAllComponents {
class TESForm;
extern "C" void FormComponentCollection_ctor(void* self);
extern "C" void FormComponentCollection_InitFormComponentArray(void* self, void* arg);
extern "C" void FormComponentCollection_InitAllComponents(void* self, void* arg);
extern "C" void FormComponentCollection_dtor(void* self);

extern "C" void TESForm_InitAllComponents(TESForm* arg)
{
    uint8_t components[0x170];
    FormComponentCollection_ctor(components);
    FormComponentCollection_InitFormComponentArray(components, arg);
    FormComponentCollection_InitAllComponents(components, arg);
    FormComponentCollection_dtor(components);
}
}   // namespace ns_TESForm_InitAllComponents

// @f4 0x1401546f0  shared/formcomponents/TESForm.cpp:2387
namespace ns_TESForm_BelongsInGroup {

struct ShaderLookupEntry {
    unsigned int identifier;
    char reserved[20];
};

struct TESEffectShader {
    char base[0x1A];
    unsigned char lookupIndex;
};

extern unsigned int formEnumString_2_iFormString;
extern ShaderLookupEntry formEnumString_0_iFormString[];

bool TESForm_BelongsInGroup(const TESEffectShader* shader, const FORM* apGroupFORM) {
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString && apGroupFORM->iFormID == 0) {
        if (apGroupFORM->flags == formEnumString_0_iFormString[shader->lookupIndex].identifier) {
            result = true;
        }
    }
    return result;
}
}   // namespace ns_TESForm_BelongsInGroup

// @f4 0x140154740  shared/formcomponents/TESForm.cpp:2409
namespace ns_TESForm_CreateGroupData {
// Fills a record header for the form when there is a header and no parent group: the form record's code, the form type's code as the flags, everything else zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

struct FORM_GROUP;

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry formEnumString_0_iFormString[];   // the form type table

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();
    void CreateGroupData(FORM* header, FORM_GROUP* group);   // TESForm's CreateGroupData

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A
};

void TESForm::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (apOutGroupFORM && !apParentGroup)
    {
        apOutGroupFORM->form = formEnumString_0_iFormString[2].recordCode;
        apOutGroupFORM->formID = 0;
        apOutGroupFORM->flags = formEnumString_0_iFormString[formType].recordCode;
        apOutGroupFORM->length = 0;
        apOutGroupFORM->versionControl = 0;
        apOutGroupFORM->formVersion = 0;
        apOutGroupFORM->vcVersion = 0;
    }
}
}   // namespace ns_TESForm_CreateGroupData

// @f4 0x140154780  shared/formcomponents/TESForm.cpp:2645
// Always false (a trivial override).
bool TESForm_IsParentForm()
{
    return false;
}

// @f4 0x140154790  shared/formcomponents/TESForm.cpp:2652
// Always false (a trivial override).
bool TESForm_IsParentFormTree()
{
    return false;
}

// @f4 0x1401547a0  shared/formcomponents/TESForm.cpp:5356
namespace ns_TESForm_SetInGameFormFlags {
// Sets or clears bits in a word of the object it is given, then hands the object to one of the
// slots of that object's own table and answers with what the slot answers.  The third argument
// picks which of the two happens: when it is set, the bits named by the second argument are turned
// on in the word; when it is clear, exactly those bits are turned off and every other bit of the
// word is left as it was.  The hand-off is the last thing done and is left to answer for this
// function: it goes to the slot by jump, with the object and the flag 1.
// src: no name is recoverable for this function.  Nothing in the executable points at it as data -
// its cross-references are all code, so it sits in no table of pointers and is not itself a table
// body - and it reads no string; the table it jumps through belongs to its argument, not to it.
// The two operations and the flag they are chosen by are what it is called here for.

// The object, as far as this function sees it: the table it dispatches through, and the word at
// +0x18 whose bits are written here.
struct TESForm
{
    void**        table;   // 0x00 its own table; the slot at +0x68 is what this hands the object to
    unsigned char gap_08[0x10];
    uint16_t      sInGameFormFlags;    // 0x18
    bool SetInGameFormFlags(uint16_t mask, bool setNotClear);
};

// What that slot is called with: the object, and a flag this function passes as 1.  Whatever it
// answers becomes this function's answer unchanged.
typedef bool (*Handoff)(TESForm* self, uint32_t flag);

bool TESForm::SetInGameFormFlags(uint16_t ausFlags, bool abBool)
{
    if (abBool)
    {
        sInGameFormFlags |= ausFlags;
    }
    else
    {
        sInGameFormFlags &= (uint16_t)~ausFlags;
    }

    return ((Handoff)table[0x68 / sizeof(void*)])(this, 1);
}
}   // namespace ns_TESForm_SetInGameFormFlags

// @f4 0x1401547d0  shared/formcomponents/TESForm.cpp:3932
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt14ByFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[5]) & 0xffffff;
}

// @f4 0x1401547e0  shared/formcomponents/TESForm.cpp:3940
// Reasoned: whether the form id at 0x14 matches in its low 24 bits (the same object in any file).
struct TESForm_FormIDMatchesWithoutIndex_Form
{
    bool TESForm_FormIDMatchesWithoutIndex(uint32_t formID) const;

    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

bool TESForm_FormIDMatchesWithoutIndex_Form::TESForm_FormIDMatchesWithoutIndex(uint32_t id) const
{
    return ((formID ^ id) & 0xFFFFFF) == 0;
}

// @f4 0x1401549f0  shared/formcomponents/TESForm.cpp:4026
class TESFile;

TESFile* TESFile_GetIndexFile(TESFile* file, uint32_t index);
void TESFile_AdjustFormIDFileIndex(TESFile* file, uint32_t& id);


// Turns a file-relative form id into a load-order one (hard-coded ids 1-0x7ff stay as they are).  src: modding community (CommonLibF4 + Address Library)
void TESForm::AddCompileIndex(uint32_t& id, TESFile* file)
{
    if (id - 1 > 0x7FE && file) {
        TESFile* master = TESFile_GetIndexFile(file, (id >> 24) + 1);
        if (!master) {
            master = file;
        }
        TESFile_AdjustFormIDFileIndex(master, id);
    }
}

// @f4 0x140154a50  shared/formcomponents/TESForm.cpp:977
namespace ns_TESForm_ReleaseFormDataStructures {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
};
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();
void BSTScatterTableBase_dtor_uint_TESForm(void* object) throw();
void TESForm_AllFormsByEditorID_dtor(void* object) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Block
{
    char pad[8];
    char body[8];
};

extern Block* TESForm_pAllForms;
extern void* TESForm_pAllFormsByEditorID;

void TESForm_ReleaseFormDataStructures()
{
    ScopedMemoryContext scope(0x62);
    Block* a = TESForm_pAllForms;
    if (a)
    {
        BSTScatterTableBase_dtor_uint_TESForm(a->body);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(a, false);
        TESForm_pAllForms = 0;
    }
    void* b = TESForm_pAllFormsByEditorID;
    if (b)
    {
        TESForm_AllFormsByEditorID_dtor(b);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(b, false);
        TESForm_pAllFormsByEditorID = 0;
    }
}
}   // namespace ns_TESForm_ReleaseFormDataStructures

// @f4 0x140154b40  shared/formcomponents/TESForm.cpp:679
namespace ns_TESForm_GetFormComponent {
// src: RTTI
class TESFileArray;
struct TESForm {
    void* unk00;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    void* GetFormComponent(uint32_t signature, void* request);
};

typedef void* (*FormComponentFactory)(TESForm* form, uint32_t signature, void* request);

extern FormComponentFactory pComponentAccessFuncA[];

static inline FormComponentFactory& GetFactory(uint32_t type)
{
    return pComponentAccessFuncA[type];
}

void* TESForm::GetFormComponent(uint32_t auiComponentType, void* request)
{
    if (GetFactory(formType))
        return GetFactory(formType)(this, auiComponentType, request);
    return 0;
}
}   // namespace ns_TESForm_GetFormComponent

// @f4 0x140154b60  shared/formcomponents/TESForm.cpp:691
namespace ns_TESForm_GetFormComponent_2 {
// addr: 0x140154b60
// src: reasoned name

struct TESForm {
    char pad[0x1a];
    uint8_t cFormType;
};

#ifdef __clang__
// The original tail call returns the component pointer in the full RAX.
typedef void* (*LocalFn)(void*, int, int);
extern LocalFn pComponentAccessFuncA[]
    __asm__("?pComponentAccessFuncA@ns_TESForm_GetFormComponent_2@@3PAP6AHPEAXHH@ZA");
void* TESForm_GetFormComponent_2(TESForm*, int, int)
    __asm__("?TESForm_GetFormComponent_2@ns_TESForm_GetFormComponent_2@@YAHPEAUTESForm@1@HH@Z");
void* TESForm_GetFormComponent_2(TESForm* self, int auiComponentType, int b)
#else
typedef int (*LocalFn)(void*, int, int);
extern LocalFn pComponentAccessFuncA[];

int TESForm_GetFormComponent_2(TESForm* self, int auiComponentType, int b)
#endif
{
    auto callAt = [](uint8_t i, TESForm* s, int x, int y) { return pComponentAccessFuncA[i](s, x, y); };
    if (pComponentAccessFuncA[self->cFormType])
        return callAt(self->cFormType, self, auiComponentType, b);
    return 0;
}
}   // namespace ns_TESForm_GetFormComponent_2

// @f4 0x140154b80  shared/formcomponents/TESForm.cpp:957
namespace ns_TESForm_InitializeFormDataStructures {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
struct MemoryManager {
  void *Allocate(size_t, unsigned, bool);
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
  }
};
extern __declspec(thread) unsigned etMemContextS;
struct ScatterTable {
  char policies[12];
  unsigned capacity, free, good;
  const void *sentinel;
  void *allocator;
  ScatterEntry *entries;
  static unsigned bucketCount(unsigned requested) {
    unsigned n = 1, shifts = 31;
    while (n < requested && shifts--)
      n *= 2;
    return n;
  }
  void setCapacity(unsigned n, const void *end) {
    capacity = n;
    free = n;
    good = n;
    sentinel = end;
  }
  void clearLinks() {
    if (entries) {
      unsigned count = capacity;
      ScatterEntry *entry = entries;
      while (count--)
        (entry++)->next = 0;
    }
  }
};
extern ScatterTable *TESForm_pAllForms;
extern ScatterTable *TESForm_pAllFormsByEditorID;
extern const unsigned BSTScatterTableKernel_deadbeef_uint_TESForm, BSTScatterTableKernel_deadbeef_BSFixedString_TESForm;
struct MemoryContext {
  unsigned prev;
  explicit MemoryContext(unsigned n) : prev(etMemContextS) {
    etMemContextS = n;
  }
  void restore() const { etMemContextS = prev; }
};
void TESForm_InitializeFormDataStructures() {
  MemoryContext context(98);
  if (!TESForm_pAllForms) {
    void *block = MemoryManager::GetSingleton()->Allocate(
        sizeof(ScatterTable), 0, false);
    if (block) {
      ScatterTable *table = new (block) ScatterTable;
      unsigned n = ScatterTable::bucketCount(262144);
      table->setCapacity(n, &BSTScatterTableKernel_deadbeef_uint_TESForm);
      table->entries = static_cast<ScatterEntry *>(
          MemoryManager::GetSingleton()->Allocate(n * sizeof(ScatterEntry),
                                                       0, false));
      table->clearLinks();
      TESForm_pAllForms = table;
    } else
      TESForm_pAllForms = 0;
  }
  if (!TESForm_pAllFormsByEditorID) {
    void *block = MemoryManager::GetSingleton()->Allocate(
        sizeof(ScatterTable), 0, false);
    if (block) {
      ScatterTable *table = new (block) ScatterTable;
      unsigned n = ScatterTable::bucketCount(4001);
      table->setCapacity(n, &BSTScatterTableKernel_deadbeef_BSFixedString_TESForm);
      table->entries = static_cast<ScatterEntry *>(
          MemoryManager::GetSingleton()->Allocate(n * sizeof(ScatterEntry),
                                                       0, false));
      table->clearLinks();
      TESForm_pAllFormsByEditorID = table;
    } else
      TESForm_pAllFormsByEditorID = 0;
  }
  context.restore();
}
}   // namespace ns_TESForm_InitializeFormDataStructures

// @f4 0x140154db0  shared/formcomponents/TESForm.cpp:2634
namespace ns_TESForm_FreeFormBuffer {
class MemoryManager;
class TESForm;
class MemoryManager {
    friend class TESForm;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    void FreeFormBuffer();
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * TESForm_pFormBuffer;
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 0x140154db0
void TESForm::FreeFormBuffer()
{
    uint8_t *self = (uint8_t *)this;
    struct { uint32_t v; } w_v1;
    uint8_t *v2;
    bool v4;

    v2 = TESForm_pFormBuffer;
    v4 = MemoryManager_Instance_uiinitFence != 2;
    w_v1.v = etMemContextS;
    etMemContextS = 0x62;
    if (v4) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
    etMemContextS = w_v1.v;
    TESForm_pFormBuffer = (uint8_t *)0x0;
    return;
}
}   // namespace ns_TESForm_FreeFormBuffer

// @f4 0x140154e40  shared/formcomponents/TESForm.cpp:6473
extern "C" void* BGSBipedObjectForm_GetFormAsBipedObject(void* obj);

struct Cls;

struct Vtbl {
    uint8_t unk00[0x240];
    uint32_t (__fastcall* GetSomething)(Cls* self);
};

struct Cls {
    Vtbl* vtable;
};

extern "C" uint32_t TESForm_GetFilledSlots(Cls* self)
{
    void* sub = BGSBipedObjectForm_GetFormAsBipedObject(self);
    if (sub != nullptr) {
        return *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(sub) + 8);
    }
    uint32_t result = self->vtable->GetSomething(self);
    if (result == 0xFFFFFFFFU) {
        result = 0;
    }
    return result;
}

// @f4 0x140154e80  shared/formcomponents/TESForm.cpp:6492
int TESForm_GetFilledSlotsImpl()
{
    return -1;
}

// @f4 0x140154e90  shared/formcomponents/TESForm.cpp:6501
float TESForm_GetDesirability()
{
    return 0.0f;
}

// @f4 0x140154ea0  shared/formcomponents/TESForm.cpp:7685
namespace ns_GetAsActor_TESForm {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

extern "C" TESForm* GetAsActor_TESForm(TESForm* apForm)
{
    if (apForm != nullptr)
    {
        if (apForm->cFormType == 0x41)
        {
            return apForm;
        }
    }
    return nullptr;
}
}   // namespace ns_GetAsActor_TESForm

// @f4 0x140154ec0  shared/formcomponents/TESForm.cpp:7693
namespace ns_GetAsActor_TESForm_2 {

extern "C" TESForm* GetAsActor_TESForm_2(TESForm* apForm)
{
    if (apForm != nullptr)
    {
        if (apForm->cFormType == 0x41)
        {
            return apForm;
        }
    }
    return nullptr;
}
}   // namespace ns_GetAsActor_TESForm_2

// @f4 0x140154ee0  shared/formcomponents/TESForm.cpp:5334
namespace ns_TESFormUtils_IsSpellForm {

// True for forms of type 0x19 or 0x1A.
bool TESFormUtils_IsSpellForm(TESForm* apForm)
{
    bool result = false;
    if (apForm) {
        int type = apForm->cFormType;
        if (type >= 0x19 && type <= 0x1A)
            result = true;
    }
    return result;
}
}   // namespace ns_TESFormUtils_IsSpellForm

// @f4 0x140154f10  shared/formcomponents/TESForm.cpp:6528
struct KeyedEntry {
    void* key;
    void* value;
};

// A small BSTArray of keyed entries.  src: modding community (BSTArray)
struct KeyedEntryArray {
    KeyedEntry* begin() const { return size == 0 ? 0 : data; }
    KeyedEntry* end() const { return size == 0 ? 0 : data + size; }

    KeyedEntry* Find(void* key) {
        for (KeyedEntry* it = begin(), *last = end(); it != last; ++it) {
            if (it->key == key) {
                return it;
            }
        }
        return 0;
    }

    KeyedEntry* data;
    uint64_t capacity;
    uint32_t size;
};

// Returns the entry whose key is key, or null.
KeyedEntry* BGSTypedFormValuePair_GetFormValuePair(KeyedEntryArray* array, void* key) {
    return array ? array->Find(key) : 0;
}

// @f4 0x140154f60  shared/formcomponents/TESForm.cpp:6550
namespace ns_BGSTypedFormValuePair_GetFormValue {

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

inline const Pair* FindPair(FormValues* values, const TESForm* form)
{
    if (values) {
        const Pair* pair = values->begin();
        const Pair* end = values->end();
        const Pair* result = nullptr;
        while (pair != end) {
            if (pair->first == form) {
                result = pair;
                break;
            }
            ++pair;
        }
        return result;
    }
    return 0;
}

// src: PC_PDB_2019 0x140154f60
unsigned int GetFormValue(FormValues* apPairs, const TESForm* apForm)
{
    const Pair* pair = FindPair(apPairs, apForm);
    return pair ? pair->second.integer : 0;
}
}
}   // namespace ns_BGSTypedFormValuePair_GetFormValue

// @f4 0x140154fb0  shared/formcomponents/TESForm.cpp:6559
namespace ns_BGSTypedFormValuePair_GetFormValueFloat {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

inline const Pair* FindPair(FormValues* values, const TESForm* form)
{
    if (values) {
        const Pair* pair = values->begin();
        const Pair* end = values->end();
        const Pair* result = nullptr;
        while (pair != end) {
            if (pair->first == form) {
                result = pair;
                break;
            }
            ++pair;
        }
        return result;
    }
    return nullptr;
}

// src: PC_PDB_2019 0x140154fb0
float GetFormValueFloat(FormValues* apPairs, const TESForm* apForm)
{
    const Pair* pair = FindPair(apPairs, apForm);
    return pair ? pair->second.real : 0.0f;
}
}
}   // namespace ns_BGSTypedFormValuePair_GetFormValueFloat

// @f4 0x140155280  shared/formcomponents/TESForm.cpp:6615
namespace ns_BGSTypedFormValuePair_RemoveForm {
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
__forceinline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


class BGSTypedFormValuePair {
public:
    union SharedVal {
        uint32_t uiValue;
        float fValue;
    };
    struct FormPair {   // BSTTuple<TESForm*, SharedVal>
        TESForm* first;
        SharedVal second;
    };
    class PairArray {   // BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>
    public:
        ~PairArray() {
            if (Allocator.data) {
                Allocator.Deallocate();
                Base.size = 0;
            }
            BSTArrayBase_dtor(&Base);
            BSTArrayHeapAllocator_dtor(&Allocator);
        }
        FormPair* begin() const { return Base.size == 0 ? 0 : static_cast<FormPair*>(Allocator.data); }
        FormPair* end() const { return Base.size == 0 ? 0 : static_cast<FormPair*>(Allocator.data) + Base.size; }
        bool empty() const { return Base.size == 0; }
        __forceinline uint32_t Find(const TESForm* apForm) const {
            uint32_t uiIndex = 0;
            for (const FormPair* pPair = begin(), *pEnd = end(); pPair != pEnd; ++pPair, ++uiIndex) {
                if (pPair->first == apForm)
                    return uiIndex;
            }
            return 0xffffffff;
        }
        void RemoveAt(uint32_t auiIndex) {
            if (Base.size == 1) {
                if (Allocator.data)
                    Base.size = 0;
            } else {
                Base.MoveItems(Allocator.data, auiIndex, auiIndex + 1, Base.size - auiIndex - 1, sizeof(FormPair));
                --Base.size;
            }
        }
        BSTArrayHeapAllocator Allocator;   // 00
        BSTArrayBase Base;                 // 10
    };
    static void RemoveForm(PairArray*& arpPairs, const TESForm* apForm);
};

// src: PC_PDB_2019 0x140155280
void BGSTypedFormValuePair::RemoveForm(PairArray*& arpPairs, const TESForm* apForm) {
    if (arpPairs) {
        uint32_t uiIndex = arpPairs->Find(apForm);
        if (uiIndex != 0xffffffff) {
            arpPairs->RemoveAt(uiIndex);
            if (arpPairs->empty()) {
                PairArray* pPairs = arpPairs;
                if (pPairs) {
                    pPairs->~PairArray();
                    GetMemoryManager().Deallocate(pPairs, false);
                }
                arpPairs = 0;
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_RemoveForm

// @f4 0x1401553b0  shared/formcomponents/TESForm.cpp:6869
namespace ns_BGSTypedFormValuePair_Copy {
// A heap block holding an item array: the heap allocator lives at offset 0 and
// the element count at offset 0x10.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BGSTypedFormValuePair_Clear(ItemArray** self);
void MemoryManager_UpdateInitState(void* memoryManager, uint32_t* initState);
ItemArray* MemoryManager_Allocate(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArray_CopyTo_TESForm(const ItemArray* src, ItemArray* dest);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// Replaces *self with a freshly allocated copy of src's items.
// src: reasoned name (deep-copies an item array into a new heap block)
void CopyItemArray(ItemArray** arpPairs, ItemArray* apCopyPairs)
{
    BGSTypedFormValuePair_Clear(arpPairs);

    if (apCopyPairs) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ItemArray* copy = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ItemArray), 0, false);
        if (copy) {
            BSTArrayHeapAllocator_ctor(&copy->allocator);
            BSTArrayBase_ctor(&copy->base);
        } else {
            copy = 0;
        }

        *arpPairs = copy;
        BSTArray_CopyTo_TESForm(apCopyPairs, copy);
    }
}
}   // namespace ns_BGSTypedFormValuePair_Copy

// @f4 0x140155450  shared/formcomponents/TESForm.cpp:6685
namespace ns_BGSTypedFormValuePair_Clear {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BGSTypedFormValuePair_Clear(int64_t *arpPairs)

{
  int64_t *value1;

  value1 = (int64_t *)*arpPairs;
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    *arpPairs = 0;
    return;
  }
  *arpPairs = 0;
  return;
}
}   // namespace ns_BGSTypedFormValuePair_Clear

// @f4 0x1401554f0  shared/formcomponents/TESForm.cpp:6696
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt10OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[4];
    }
    return 0;
}

// @f4 0x140155510  shared/formcomponents/TESForm.cpp:6705
namespace ns_BGSTypedFormValuePair_FindIndexForForm {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

// src: PC_PDB_2019 0x140155510
unsigned int FindIndexForForm(const TESForm* apForm, FormValues* apPairs)
{
    if (apPairs) {
        unsigned int index = 0;
        for (const Pair& pair : *apPairs) {
            if (pair.first == apForm)
                return index;
            ++index;
        }
    }
    return static_cast<unsigned int>(-1);
}
}
}   // namespace ns_BGSTypedFormValuePair_FindIndexForForm

// @f4 0x140155560  shared/formcomponents/TESForm.cpp:6731
namespace ns_BGSTypedFormValuePair_GetPairAtIndex {
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {};

// src: reasoned name; returns the selected sixteen-byte record when its index is in range.
void* GetArrayRecordIfInRange(const RecordArray* apPairs, uint32_t auiIndex)
{
    if (apPairs && auiIndex < apPairs->size)
        return static_cast<uint8_t*>(apPairs->data) + static_cast<uint64_t>(auiIndex) * 16;
    return 0;
}
}   // namespace ns_BGSTypedFormValuePair_GetPairAtIndex

// @f4 0x140155580  shared/formcomponents/TESForm.cpp:6651
namespace ns_BGSTypedFormValuePair_ModValues {
struct Form;
struct ModifierContext;
struct ValueEntries;

struct ValueTable
{
    ValueEntries* entries;
};

struct Mod
{
    uint32_t Data_mm_Min;
    float Data_mm_Max;
    uint32_t flags;
    int16_t sStep;

    enum Mode
    {
        SetValue,
        AddScaledSource,
        AddValue
    };

    Mode GetMode() const
    {
        return static_cast<Mode>((flags >> 11) & 3);
    }
};

Form* BGSMod_Property_Mod_GetPairForm(const Mod* value);
uint32_t BGSTypedFormValuePair_GetFormValue(const ValueEntries* entries, const Form* form);
void BGSTypedFormValuePair_SetFormValue(ValueTable* values, const Form* form, uint32_t value);

void BGSTypedFormValuePair_ModValues(ValueTable* arpPairs, const Mod* arMod, const ModifierContext* apObj,
    const ValueEntries* apOrigPairs, uint8_t acRank)
{
    Form* form = BGSMod_Property_Mod_GetPairForm(arMod);
    if (form)
    {
        const int additionalRanks = acRank ? acRank - 1 : 0;
        const float amount = (arMod->sStep * 0.01f) * additionalRanks + arMod->Data_mm_Max;
        switch (arMod->GetMode())
        {
        case Mod::SetValue:
            BGSTypedFormValuePair_SetFormValue(arpPairs, form, static_cast<uint32_t>(amount));
            break;

        case Mod::AddScaledSource:
        {
            float sourceAmount = static_cast<float>(BGSTypedFormValuePair_GetFormValue(apOrigPairs, form)) * amount;
            sourceAmount += static_cast<float>(BGSTypedFormValuePair_GetFormValue(arpPairs->entries, form));
            BGSTypedFormValuePair_SetFormValue(arpPairs, form, static_cast<uint32_t>(sourceAmount));
            break;
        }

        case Mod::AddValue:
        {
            const float current = static_cast<float>(BGSTypedFormValuePair_GetFormValue(arpPairs->entries, form));
            BGSTypedFormValuePair_SetFormValue(arpPairs, form, static_cast<uint32_t>(current + amount));
            break;
        }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ModValues

// @f4 0x140155b50  shared/formcomponents/TESForm.cpp:6857
namespace ns_BGSTypedFormValuePair_ChangeIntToFloat {

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* result = 0;
        if (size)
            result = static_cast<T*>(data);
        return result;
    }

    T* end()
    {
        T* result = 0;
        if (size)
            result = static_cast<T*>(data) + size;
        return result;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

// src: PC_PDB_2019 0x140155b50
void ChangeIntToFloat(FormValues*& arpPairs)
{
    if (arpPairs) {
        for (Pair& pair : *arpPairs)
            pair.second.real = static_cast<float>(pair.second.integer);
    }
}
}
}   // namespace ns_BGSTypedFormValuePair_ChangeIntToFloat

// @f4 0x140155bb0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESForm_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140155bc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESForm_lambda_3917b636_operator_call

// @f4 0x140155c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESForm_lambda_4b841932_operator_call {

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESForm_lambda_4b841932_operator_call

// @f4 0x140155c60  shared/formcomponents/TESForm.cpp:369
namespace ns_GetFormFactory {
// src: PC_PDB_2019 0x140155c60

class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual unsigned int GetFormType();
    virtual const char* GetName();
};

extern bool bFormFactoriesInitialized;
extern IFormFactory* pFormFactoriesA[0x9F];

namespace
{
    IFormFactory* GetFormFactory(const char* apName)
    {
        IFormFactory* pFactory = nullptr;
        if (!bFormFactoriesInitialized)
        {
            memset(pFormFactoriesA, 0, sizeof(pFormFactoriesA));
            bFormFactoriesInitialized = true;
        }

        for (uint32_t i = 0; i < 0x9F; i++)
        {
            if (pFormFactoriesA[i])
            {
                const char* pName = pFormFactoriesA[i]->GetName();
                if (pName && _stricmp(apName, pName) == 0)
                {
                    pFactory = pFormFactoriesA[i];
                    i = 0x9F;
                }
            }
        }

        return pFactory;
    }
}
}   // namespace ns_GetFormFactory

// @f4 0x140155d70  shared/formcomponents/TESForm.cpp:7759
namespace ns_TESForm_lambda_e94a1810_operator_call {
struct ObjectOperationContext {
    void** target;
};
extern void BGSSaveGameBuffer_SaveFormID(void* target, void* source, uint32_t options);

// src: reasoned name; applies the operation and continues traversal.
uint32_t DispatchObjectOperation(ObjectOperationContext* context, void* aID)
{
    BGSSaveGameBuffer_SaveFormID(*context->target, aID, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESForm_lambda_e94a1810_operator_call

// @f4 0x140155da0  shared/formcomponents/TESForm.cpp:7777
namespace ns_TESForm_lambda_88284715_operator_call {
struct KeyedManager;
extern KeyedManager* pSaveLoadGame;
extern void BGSSaveLoadGame_ClearFormID(KeyedManager* manager, uint32_t key);

uint32_t TESForm_lambda_88284715_operator_call(void* context, uint32_t aiID)
{
    (void)context;
    BGSSaveLoadGame_ClearFormID(pSaveLoadGame, aiID);
    return BSContainer::Continue;
}
}   // namespace ns_TESForm_lambda_88284715_operator_call

// @f4 0x140155dc0  shared/formcomponents/TESForm.cpp:7780
namespace ns_TESForm_lambda_88284715_helper_func_cdecl {
struct KeyedManager;
extern KeyedManager* pSaveLoadGame;
extern void BGSSaveLoadGame_ClearFormID(KeyedManager* manager, uint32_t key);

uint32_t TESForm_lambda_88284715_helper_func_cdecl(uint32_t aiID)
{
    BGSSaveLoadGame_ClearFormID(pSaveLoadGame, aiID);
    return BSContainer::Continue;
}
}   // namespace ns_TESForm_lambda_88284715_helper_func_cdecl

// @f4 0x140155e10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESForm_lambda_eaa1f53e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESForm_lambda_eaa1f53e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESForm_lambda_eaa1f53e_operator_call

// @f4 0x140155e90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESForm_lambda_5796a19a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESForm_lambda_5796a19a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESForm_lambda_5796a19a_operator_call

// @f4 0x140155f20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESForm_lambda_5094b736_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESForm_lambda_5094b736_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESForm_lambda_5094b736_operator_call

// @f4 0x140155f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESForm_lambda_5094b736_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESForm_lambda_5094b736_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESForm_lambda_5094b736_helper_func_cdecl

// @f4 0x140155f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESForm_lambda_e02b1662_operator_call {

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESForm_lambda_e02b1662_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESForm_lambda_e02b1662_operator_call

// @f4 0x140155fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESForm_lambda_e02b1662_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESForm_lambda_e02b1662_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESForm_lambda_e02b1662_helper_func_cdecl

// @f4 0x140156080  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESForm: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESForm(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1401560a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESForm_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESForm_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESForm_BSIntToType

// @f4 0x140156210  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor

// @f4 0x1401562e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor

// @f4 0x1401563d0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_TESForm {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown {
public:
    Unknown_Iterator<const Unknown_Item> begin() const
    {
        const Unknown_Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<const Unknown_Item>(first);
    }
    Unknown_Iterator<const Unknown_Item> end() const
    {
        const Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<const Unknown_Item>(last);
    }

    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }
    Unknown_Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize_TESForm(uint32_t count);

    void Push(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo_TESForm(const Unknown& source, Unknown& arDestArray)
{
    if (arDestArray.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            arDestArray[i++] = item;
        }
        arDestArray.BSTArray_SetSize_TESForm(source.base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < source.base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, source.base.size, 16);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : source) {
        if (i < count) {
            arDestArray[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_TESForm

// @f4 0x140156560  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_88284715 {
extern "C" void* pSaveLoadGame;
extern "C" void BGSSaveLoadGame_ClearFormID(void* g, uint32_t key);
struct Entry {
    uint32_t key;
    uint32_t pad04;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140156560
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        BGSSaveLoadGame_ClearFormID(pSaveLoadGame, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_88284715

// @f4 0x140156600  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_e94a1810 {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* ctx, uint32_t key, uint32_t flag);
struct Entry {
    uint32_t key;
    uint32_t pad04;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140156600
void TraverseEntries(Table* table, void*** arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        BGSSaveGameBuffer_SaveFormID(**arFunctor, it.cur->key, 0);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_e94a1810

// @f4 0x1401566a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_88284715 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The save and load manager.  src: RTTI
class BGSSaveLoadGame {
public:
    // BGSSaveLoadGame::ClearFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveLoadGame_ClearFormID(uint32_t formID);
};

// The save and load manager.  src: reasoned
extern BGSSaveLoadGame* pSaveLoadGame;

// A hash table: a set of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormIDSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_88284715(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_882847157124622d861aca2587af5b98_>: clears each form id from the save manager
// (the lambda's type has no name in C++).
struct ClearFormIDs88284715 {
    BSContainer::ForEachResult operator()(const uint32_t& formID)
    {
        pSaveLoadGame->BGSSaveLoadGame_ClearFormID(formID);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormIDSet::BSTScatterTableBase_ForEachImpl_lambda_88284715<ClearFormIDs88284715>(ClearFormIDs88284715& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_88284715

// @f4 0x140156740  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e94a1810 {
// src: PC_PDB_2019 0x140156740
// Shared/FormComponents/TESForm.cpp
// Visits the used slots of a scatter table and saves each key as a form ID.


struct BSTScatterTableEntry
{
    unsigned int key;                 // +0x00
    unsigned int value;               // +0x04
    BSTScatterTableEntry* next;       // +0x08
};

// A functor that saves each visited form ID. The owning buffer is held by
// reference to the caller's pointer variable.
struct FormIDSaveFunctor
{
    BGSSaveGameBuffer** m_ppBuffer; // +0x00

    void operator()(const BSTScatterTableEntry& aEntry) const
    {
        (*m_ppBuffer)->SaveFormID(aEntry.key, 0);
    }
};

// The set's ForEach wrapper: it keeps the caller's functor by reference and
// forwards each entry to it.
struct FormIDSetForEachShim
{
    const FormIDSaveFunctor& m_Functor; // +0x00

    void operator()(const BSTScatterTableEntry& aEntry) const
    {
        m_Functor(aEntry);
    }
};

// Moves the cursor to the next used slot; false when the table is exhausted.
static __forceinline bool AdvanceToUsed(const BSTScatterTableEntry*& apEntry,
                                        const BSTScatterTableEntry* apEnd)
{
    if (apEntry >= apEnd)
        return false;
    if (apEntry->next)
        return false;
    ++apEntry;
    return true;
}

class BSTScatterTableBase
{
public:
    void ForEachImpl(const FormIDSetForEachShim& aFunctor) const;

private:
    uint32_t m_unk00;                     // +0x00
    uint32_t m_uiCapacity;                // +0x04
    uint32_t m_unk08;                     // +0x08
    uint32_t m_unk0C;                     // +0x0C
    uint32_t m_unk10;                     // +0x10
    uint32_t m_unk14;                     // +0x14
    uint32_t m_unk18;                     // +0x18
    uint32_t m_unk1C;                     // +0x1C
    const BSTScatterTableEntry* m_pTable; // +0x20
};

void BSTScatterTableBase::ForEachImpl(const FormIDSetForEachShim& aFunctor) const
{
    const BSTScatterTableEntry* pEntry = nullptr;
    const BSTScatterTableEntry* pEnd = nullptr;
    if (m_pTable)
    {
        pEntry = m_pTable;
        pEnd = m_pTable + m_uiCapacity;
        while (AdvanceToUsed(pEntry, pEnd))
        {
        }
    }
    const BSTScatterTableEntry* pEnd2 = nullptr;
    if (m_pTable)
        pEnd2 = m_pTable + m_uiCapacity;
    while (pEntry != pEnd2)
    {
        aFunctor(*pEntry);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e94a1810

// @f4 0x140156840  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_TESForm_TESForm(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_TESForm_TESForm(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}

// @f4 0x140156910  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_TESForm {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_TESForm(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_TESForm

// @f4 0x1401569d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESForm {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_TESForm(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESForm(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_TESForm(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm

// @f4 0x140156b40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESForm_2 {

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESForm_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESForm_2(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_2

// @f4 0x140156cb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESForm_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESForm(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_TESForm(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_TESForm_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESForm(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_TESForm(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESForm_BSTScatterTableKernel

// @f4 0x140156d40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESForm_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESForm_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESForm_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESForm_BSTScatterTableHeapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BSTScatterTableKernel

// @f4 0x140156dd0  bscore/bsstring.h:649
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_ctor_TESForm {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_char_1_DynamicMemoryManagementPol_ctor_TESForm(Object* apThis, unsigned __int64 apString)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	BSStringT_char_1_DynamicMemoryManagementPol_Set(apThis, apString, 0);
	return apThis;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_ctor_TESForm

// @f4 0x140156e00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESForm {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESForm(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESForm

// @f4 0x140156e50  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int_TESForm_ctor {
void BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_TESForm_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_TESForm_ctor

// @f4 0x140156e70  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_BSFixedString_TESForm_ctor {
void BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(void* apThis);

void* BSTDefaultScatterTable_BSFixedString_TESForm_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_BSFixedString_TESForm_ctor

// @f4 0x140156e90  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_unsigned_int_TESForm_BSTDefaultScatterTable_ctor {
void BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(void*);

void* BSTHashMap_unsigned_int_TESForm_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_unsigned_int_TESForm_BSTDefaultScatterTable_ctor

// @f4 0x140156eb0  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_BSFixedString_TESForm_BSTDefaultScatterTable_ctor {
void BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(void*);

void* BSTHashMap_BSFixedString_TESForm_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_BSFixedString_TESForm_BSTDefaultScatterTable_ctor

// @f4 0x140156ed0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_uint_TESForm_BSTDefaultScatterTable {
void BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(void*);

void* BSTHashMapBase_ctor_uint_TESForm_BSTDefaultScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_uint_TESForm_BSTDefaultScatterTable

// @f4 0x140156ef0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_TESForm_BSTDefaultScatterTable {
void BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(void*);

void* BSTHashMapBase_ctor_BSFixedString_TESForm_BSTDefaultScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_TESForm_BSTDefaultScatterTable

// @f4 0x140156f30  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_TESForm_BSTScatterTableDefaultKVStorage {
void BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_TESForm_BSTScatterTableDefaultKVStorage(void* apThis)
{
	BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_TESForm_BSTScatterTableDefaultKVStorage

// @f4 0x140156f50  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BSFixedString_TESForm {
void BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_BSFixedString_TESForm(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSFixedString_TESForm

// @f4 0x140156f90  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator {
extern char BSTScatterTableKernel_deadbeef_uint_TESForm;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_uint_TESForm;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_uint_TESForm_BSTScatterTableHeapAllocator

// @f4 0x140157070  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_TESForm;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_BSFixedString_TESForm;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator

// @f4 0x140157340  shared/formcomponents/TESForm.h:1000
namespace ns_TESForm_AllFormsByEditorID_ctor {
void BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(void*);

void* TESForm_AllFormsByEditorID_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_TESForm_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_TESForm_AllFormsByEditorID_ctor

// @f4 0x1401573c0  shared/formcomponents/TESForm.cpp:1968
// addr: 0x1401573c0
// src: RTTI (BSVMLoadTask vtable)

extern "C" void IOTask_ctor(void*, int, bool);
extern unsigned char BSVMLoadTask_vftable[];

struct LoadTask { void* vtable; char pad[0x58]; };

LoadTask* BSVMLoadTask_ctor(LoadTask* self, void* a, unsigned int b, void* c, void* d, char e)
{
    IOTask_ctor(self, e != 0, true);
    *(void* *)&((fields::BSVMLoadTask *)self)->pBuffer = a;
    self->vtable = BSVMLoadTask_vftable;
    *(void* *)&((fields::BSVMLoadTask *)self)->pDestFile = d;
    *(void* *)&((fields::BSVMLoadTask *)self)->uiBufferSize = (void*)(uint64_t)b;
    *(void* *)&((fields::BSVMLoadTask *)self)->kObjHandle = c;
    return self;
}

// @f4 0x1401574a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESForm {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESForm();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::BSTArray_dtor_TESForm()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESForm

// @f4 0x140157570  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_TESForm {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_TESForm(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_TESForm(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_TESForm(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_TESForm

// @f4 0x140157630  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_TESForm {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_TESForm(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_TESForm(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_TESForm(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_TESForm

// @f4 0x140157750  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_BSStorageDefs {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct StreamBuffer;

void MemoryManager_AutoScrapBuffer_dtor(void* member) throw();

// Heap block whose member at 0x08 is torn down by its own routine.
struct StreamBuffer
{
    ~StreamBuffer() { MemoryManager_AutoScrapBuffer_dtor(&member); }

    void* Capacity;
    uint8_t member[0x10];  // 0x08
};

// Owning pointer to a heap-allocated state block.
struct OwnedStatePointer
{
    StreamBuffer* state;

    void std_unique_ptr_dtor_BSStorageDefs();
};

// Destroys and frees the owned state block, if any.
void OwnedStatePointer::std_unique_ptr_dtor_BSStorageDefs()
{
    StreamBuffer* current = state;
    if (current)
    {
        current->~StreamBuffer();
        GameHeapFree(current);
    }
}
}   // namespace ns_std_unique_ptr_dtor_BSStorageDefs

// @f4 0x1401577a0  shared/formcomponents/TESForm.h:1001
#pragma push_macro("LocalBSFixedString")
namespace ns_TESForm_AllFormsByEditorID_dtor {
// addr: 0x1401577a0
// src: reasoned from PC_PDB_2019 0x1401577a0

#define LocalBSFixedString BSFixedString
// Destroys the editor-ID map: frees its entry table and resets its counters.

class TESForm;

class LocalBSFixedString
{
public:
    ~LocalBSFixedString();

    const char* data; // +0x00
};

struct ScatterEntry
{
    LocalBSFixedString key;      // +0x00
    TESForm* value;         // +0x08
    ScatterEntry* next;     // +0x10
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_BSFixedString_TESForm(const LocalBSFixedString& key, TESForm* const& value);
extern "C" void MemoryManager_Deallocate(void* manager, void* p, bool unk);
extern "C" void MemoryManager_UpdateInitState(char* manager, uint32_t* fence);
extern "C" void BSTScatterTableBase_dtor_BSFixedString_TESForm(struct ScatterTable& table);

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct ScatterTable
{
    uint32_t m_uiUnk00;      // +0x00
    uint32_t m_uiCount;      // +0x04
    uint32_t m_uiFree; uint32_t m_uiLastFree;
    uint32_t m_uiUnk10;      // +0x10
    uint32_t m_uiUnk14;      // +0x14
    uint32_t m_uiUnk18;      // +0x18
    uint32_t m_uiUnk1C;      // +0x1C
    ScatterEntry* m_pEntries; // +0x20
};

class TESForm
{
public:
    class AllFormsByEditorID
    {
    public:
        void TESForm_AllFormsByEditorID_dtor();

        uint64_t m_unk00;
        ScatterTable m_table; // +0x08
    };
};

void TESForm::AllFormsByEditorID::TESForm_AllFormsByEditorID_dtor()
{
    ScatterTable* table = &m_table;
    ScatterEntry* pEntry = table->m_pEntries;
    if (pEntry != nullptr)
    {
        uint32_t i = table->m_uiCount;
        while (i-- != 0)
        {
            if (pEntry->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_TESForm(pEntry->key, pEntry->value);
                pEntry->next = nullptr;
                pEntry->key.~LocalBSFixedString();
            }
            ++pEntry;
        }

        ScatterEntry* pEntries = table->m_pEntries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntries, false);
        table->m_pEntries = nullptr;
        table->m_uiCount = 0;
    }
    else
    {
        table->m_uiCount = 0;
    }
    table->m_uiFree = 0;
    table->m_uiLastFree = 0;

    BSTScatterTableBase_dtor_BSFixedString_TESForm(*table);
}
}   // namespace ns_TESForm_AllFormsByEditorID_dtor
#pragma pop_macro("LocalBSFixedString")

// @f4 0x140157980  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_88284715_operator_call {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_ClearFormID(unsigned __int64, unsigned int);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_88284715_operator_call(void*, Arg1* akKey)
{
	BGSSaveLoadGame_ClearFormID(pSaveLoadGame, akKey->u0);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_88284715_operator_call

// @f4 0x1401579a0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_e94a1810_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned int u0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	unsigned __int64 u0;
};

void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned int, unsigned int);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_e94a1810_operator_call(Object* apThis, Arg1* akKey)
{
	BGSSaveGameBuffer_SaveFormID(apThis->p0->p0->u0, akKey->u0, 0);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_e94a1810_operator_call

// @f4 0x1401579d0  VC/Memory:1149
namespace ns_std_default_delete_BSStorageDefs_StreamBuffer_operator_call {
extern "C" void MemoryManager_AutoScrapBuffer_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void std_default_delete_BSStorageDefs_StreamBuffer_operator_call(void* self, void* _Ptr)
{
    if (_Ptr == nullptr) {
        return;
    }
    MemoryManager_AutoScrapBuffer_dtor(reinterpret_cast<uint8_t*>(_Ptr) + 8);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_default_delete_BSStorageDefs_StreamBuffer_operator_call

// @f4 0x140157a40
namespace ns_BSTArray_scalar_deleting_dtor_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_TESForm(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_TESForm

// @f4 0x140157ac0
namespace ns_BSTHashMap_scalar_deleting_dtor_TESForm {
// The owner whose second word is initialized by the reset call.
struct OwnerBlock
{
    uint64_t tag;    // 0x00
    uint64_t body;   // 0x08
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableBase_dtor_uint_TESForm(void*);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

// Resets the block and, when asked to, runs the release pass.
void* BSTHashMap_scalar_deleting_dtor_TESForm(OwnerBlock* owner, int flags)
{
    BSTScatterTableBase_dtor_uint_TESForm(&owner->body);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, 0);
    }
    return owner;
}
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_TESForm

// @f4 0x140157b20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_TESForm(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_TESForm

// @f4 0x140157b80
namespace ns_TESForm_AllFormsByEditorID_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESForm_AllFormsByEditorID_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESForm_AllFormsByEditorID_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESForm_AllFormsByEditorID_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESForm_AllFormsByEditorID_scalar_deleting_dtor

// @f4 0x140157be0
namespace ns_BSMemStorage_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSMemStorage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSMemStorage_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSMemStorage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSMemStorage_scalar_deleting_dtor

// @f4 0x140157c40
namespace ns_BSStorage_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSStorage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSStorage_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSStorage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSStorage_scalar_deleting_dtor

// @f4 0x140157ca0
namespace ns_BSVMLoadTask_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IOTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSVMLoadTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IOTask_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSVMLoadTask_scalar_deleting_dtor

// @f4 0x140157d00
namespace ns_IFormFactory_IFactoryVisitor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFormFactory_IFactoryVisitor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);


// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IFormFactory_IFactoryVisitor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFormFactory_IFactoryVisitor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IFormFactory_IFactoryVisitor_scalar_deleting_dtor

// @f4 0x140157d50
namespace ns_ObjectFactoryVisitor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFormFactory_IFactoryVisitor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ObjectFactoryVisitor {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ObjectFactoryVisitor_scalar_deleting_dtor(ObjectFactoryVisitor* object, uint32_t flags)
{
    object->vtable = &IFormFactory_IFactoryVisitor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ObjectFactoryVisitor_scalar_deleting_dtor

// @f4 0x140157da0
namespace ns_ObjectTypeFinder_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFormFactory_IFactoryVisitor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);


// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ObjectTypeFinder_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFormFactory_IFactoryVisitor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ObjectTypeFinder_scalar_deleting_dtor

// @f4 0x140157df0
namespace ns_BSStorageDefs_StreamBuffer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_AutoScrapBuffer_dtor(void*, int);

void* BSStorageDefs_StreamBuffer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MemoryManager_AutoScrapBuffer_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSStorageDefs_StreamBuffer_scalar_deleting_dtor

// @f4 0x140157e50
namespace ns_TESForm_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESForm_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESForm_scalar_deleting_dtor

// @f4 0x140157eb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESForm {
// BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal {
    BSTTupleTESFormBGSTypedFormValuePair_SharedVal(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::Add(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESFormBGSTypedFormValuePair_SharedVal));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESFormBGSTypedFormValuePair_SharedVal*>(data)[index]) BSTTupleTESFormBGSTypedFormValuePair_SharedVal(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESForm

// @f4 0x140157f10  shared/formcomponents/TESFileContainer.h:127
uint64_t TESFileArray_AddNew(uint64_t);
uint64_t TESFileArray_Add(uint64_t);

uint64_t TESFileContainer_Add(uint64_t self, uint64_t apFile)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = TESFileArray_Add(value1);
        *reinterpret_cast<uint64_t*>(self) = callResult1;
        return callResult1;
    }
    const uint64_t callResult1 = TESFileArray_AddNew(apFile);
    *reinterpret_cast<uint64_t*>(self) = callResult1;
    return callResult1;
}

// @f4 0x140157f40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSTypedFormValuePair {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_TESForm();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_TESForm()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSTypedFormValuePair

// @f4 0x140157f80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESForm*>>
struct UintTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintTESFormEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm

// @f4 0x140157fd0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm_2 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESForm*, TESForm*>: one slot of the hash table.
struct TESFormTESFormEntry {
    void* key;
    void* value;
    TESFormTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm*, TESForm*>>
struct TESFormTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFormTESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm_2(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(TESFormTESFormEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESForm_BSTScatterTableDefaultKVStorage_TESForm_2

// @f4 0x140158070  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESForm {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESForm

// @f4 0x140158120  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESForm_BSTScatterTableDefaultKVStorage {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_TESForm_BSTScatterTableDefaultKVStorage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESForm_BSTScatterTableDefaultKVStorage

// @f4 0x1401581b0  shared/formcomponents/TESForm.cpp:1995
extern void *pIOManager_2;
void IOManager_AddPostProcessTask(void *manager, void *task);

// Forwards the load task to the task manager's queue routine.
void BSVMLoadTask_Finish(void *task)
{
    IOManager_AddPostProcessTask(pIOManager_2, task);
}

// @f4 0x1401581c0  shared/fileio/TESDataHandler.h:545
namespace ns_TESDataHandler_GetActiveFile {
class TESFile;
struct TESDataHandler {
    char m_pad_0x0[0xfa8];
    TESFile* pActiveFile;
    TESFile* GetActiveFile();
};

TESFile* TESDataHandler::GetActiveFile() { return pActiveFile; }
}   // namespace ns_TESDataHandler_GetActiveFile

// @f4 0x1401581d0  bscore/BSTArray.inl:481
namespace ns_BSTArray_GetAt_BSTTuple {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_GetAt_BSTTuple(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_GetAt_BSTTuple(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_GetAt_BSTTuple

// @f4 0x1401581e0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSFixedString_TESForm {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSFixedString_TESForm(void*);

void BSTHashMapBase_GetAt_BSFixedString_TESForm(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSFixedString_TESForm(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_TESForm

// @f4 0x1401581f0  bscore/BSTScatterTable.h:301
struct HashEntry1581f0 {
    uint32_t key;
    uint32_t unk04;
    HashEntry1581f0* next;
};

struct HashTable1581f0 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1581f0* end;
};

HashEntry1581f0* BSTScatterTableKernel_GetAt_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}

// @f4 0x140158240  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_TESForm_TESForm_2 {

struct ScatterTable
{
    uint32_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_TESForm_TESForm_2(TableEntry* entries, uint32_t hash, const uint64_t& key);
};

// Returns the entry holding key in the chain that starts at the hash's slot, or null.
TableEntry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_TESForm_TESForm_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey)
{
    TableEntry* found = 0;
    if (apTable)
    {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_TESForm_TESForm_2

// @f4 0x1401582a0  shared/formcomponents/TESForm.h:1003
namespace ns_TESForm_AllFormsByEditorID_GetAt {
extern "C" void* BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" bool BSTScatterTableBase_GetAtImpl_BSFixedString_TESForm(void* self, void* str, void* arg);

extern "C" bool TESForm_AllFormsByEditorID_GetAt(void* self, const char* apStr, void* apValue)
{
    uint8_t buffer[8];
    void* result = BSFixedString_ctor_char(buffer, apStr);
    bool ok = BSTScatterTableBase_GetAtImpl_BSFixedString_TESForm(reinterpret_cast<uint8_t*>(self) + 8, result, apValue);
    BSFixedString_dtor(buffer);
    return ok;
}
}   // namespace ns_TESForm_AllFormsByEditorID_GetAt

// @f4 0x1401582f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTSetKeyValuePolicy {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_uint_BSTSetKeyValuePolicy(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTSetKeyValuePolicy

// @f4 0x140158380  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_TESForm {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);


struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_TESForm(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_TESForm

// @f4 0x140158420  shared/formcomponents/TESForm.cpp:1973
namespace ns_BSVMLoadTask_GetDescription {
// Describes the virtual machine's load task for the IO system's task list: copies its name into the caller's
// buffer.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (BSVMLoadTask)
class BSVMLoadTask
{
public:
    virtual ~BSVMLoadTask();
    bool GetDescription(char* buffer, uint32_t size) const;
};

bool BSVMLoadTask::GetDescription(char* apDescription, uint32_t aiSize) const
{
    strcpy_s(apDescription, aiSize, "VMLoadTask");
    return true;
}
}   // namespace ns_BSVMLoadTask_GetDescription

// @f4 0x1401584b0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_uint {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& arElem)
{
    return table->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_uint

// @f4 0x140158530  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_TESForm {
// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESForm*: the counts of a hash table.
struct UintTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESFormEntry* BSTScatterTableKernel_GetNewEntry_uint_TESForm(UintTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESFormEntry* UintTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_uint_TESForm(UintTESFormEntry* apTable)
{
    UintTESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_TESForm

// @f4 0x140158590  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator {
// BSTScatterTableEntry<TESForm*, TESForm*>: one slot of the hash table.
struct TESFormTESFormEntry {
    void* key;
    void* value;
    TESFormTESFormEntry* next;
};

// BSTScatterTableKernel for keys TESForm* and values TESForm*: the counts of a hash table.
struct TESFormTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFormTESFormEntry* BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator(TESFormTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFormTESFormEntry* TESFormTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator(TESFormTESFormEntry* apTable)
{
    TESFormTESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator

// @f4 0x140158650  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESForm_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_TESForm_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESForm_Hash

// @f4 0x1401586e0  shared/formcomponents/TESForm.cpp:322
namespace ns_InitializeFactories_TESForm {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern uint8_t bFormFactoriesInitialized;
extern unsigned char pFormFactoriesA[];

void InitializeFactories_TESForm()
{
    const uint8_t value1 = bFormFactoriesInitialized;
    if (value1 != 0) {
        return;
    }
    memset_2(reinterpret_cast<uintptr_t>(pFormFactoriesA), 0, 0x4f8);
    bFormFactoriesInitialized = 1;
    return;
}
}   // namespace ns_InitializeFactories_TESForm

// @f4 0x140158750  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESForm {
// A BSTArray of 16-byte elements: the heap block first, then the element count.  src: modding community (BSTArray layout)
struct Item16 {
    uint64_t a;
    uint64_t b;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// Moves count elements from srcIndex to destIndex inside the array's own block.
template <class T>
void BSTArray<T>::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
}

template class BSTArray<Item16>;
}   // namespace ns_BSTArray_MoveItems_TESForm

// @f4 0x140158780  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_TESForm {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_TESForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_TESForm

// @f4 0x140158790  shared/formcomponents/TESForm.cpp:2001
namespace ns_BSVMLoadTask_PostProcess {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void BSVMLoadTask_PostProcess(BSVMLoadTask* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* ptr = self->pBuffer;
    ScrapHeap_Deallocate(heap, ptr);
}
}   // namespace ns_BSVMLoadTask_PostProcess

// @f4 0x140158810  bssystem/BSFixedString.h:104
namespace ns_BSFixedString_QEmptyString {
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSFixedString_QEmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSFixedString_QEmptyString

// @f4 0x140158960  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_TESForm {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESForm_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_uint_TESForm(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESForm_3(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_TESForm
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140158a70  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESForm_BSTScatterTableHeapAllocator {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESForm_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_TESForm_BSTScatterTableHeapAllocator(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESForm_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESForm_BSTScatterTableHeapAllocator
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140158b80  bscore/BSTArray.inl:1040
void BSTArray_Remove_TESForm(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x140158be0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140158c00  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESForm {
// src: PC_PDB_2019 0x140158c00
// Shared/FormComponents/TESForm.cpp

class TESForm;

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t uiValue;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(BSTArrayIterator const& arOther) : pEntry(arOther.pEntry) {}

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);

    uint32_t GetIndex(BSTArrayIterator<T> aWhere) const
    {
        return static_cast<uint32_t>(aWhere.pEntry - static_cast<T*>(data));
    }
};

template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = GetIndex(aWhere);
    if (size == 1)
    {
        if (data)
        {
            size = 0;
        }
    }
    else
    {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
        --size;
    }

    if (size == 0)
    {
        return BSTArrayIterator<T>(nullptr);
    }

    return BSTArrayIterator<T>(static_cast<T*>(data) + index);
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> FormValuePair;
template BSTArrayIterator<FormValuePair> BSTArray<FormValuePair, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<FormValuePair> aWhere);
}   // namespace ns_BSTArray_RemoveAt_TESForm

// @f4 0x140158ca0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_TESForm {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeSearchIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct RemovedValue
{
    void** destination;
};

struct EntryMap
{
    void* owner;
    EntryTable table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(EntryTable* table, Entry* entries, uint32_t hash,
    const uint32_t* key, RemovedValue* removed);

bool BSTHashMapBase_RemoveAt_uint_TESForm(EntryMap* map, const uint32_t* aKey, void** value)
{
    EntryTable* table = &map->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    RemovedValue removed = { value };
    return BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(table, table->entries, hash, aKey, &removed);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_TESForm

// @f4 0x140158d00  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_TESForm_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_TESForm_BSTScatterTableHeapAllocator(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_TESForm_BSTScatterTableHeapAllocator

// @f4 0x140158d30  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_TESForm_BSTScatterTableHeapAllocator {
struct Result {
    unsigned int value;
};

struct Owner {
    char field_00[0x20];
    void* table;
};

void BSCRC32_GenerateCRC_2(Result* out, unsigned int key, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(Owner* owner, void* table, unsigned int hash, unsigned int* key, void** value);

// Hashes the key, then forwards the owner's table, key and value to a lookup.
void BSTScatterTableBase_RemoveAtImpl_uint_TESForm(Owner* owner, unsigned int* aKey, void* value) {
    Result hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    void* argument = value;
    BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(owner, owner->table, hash.value, aKey, &argument);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_TESForm_BSTScatterTableHeapAllocator

// @f4 0x140158d90  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_uint {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_uint(UnkOwner* a_this, const uint32_t* arElem)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *arElem, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor(map, map->entries, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_uint

// @f4 0x140158de0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal_BSTArrayIterator {
namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned i;
    float f;
};
}
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> FormValue;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<FormValue, BSTArrayHeapAllocator> FormValueArray;
typedef BSTArrayIterator<FormValue> FormValueIterator;

template<>
// src: PC_PDB_2019 0x140158de0
FormValueIterator FormValueArray::RemoveFast(FormValueIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(FormValue));
    --size;
    return FormValueIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal_BSTArrayIterator

// @f4 0x140158e70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal_uint {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESForm(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::BSTArray_RemoveFast_TESForm(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal_uint

// @f4 0x140158ed0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint32_t* key, bool* removal);

bool BSTScatterTableBase_RemoveImpl_uint_BSTSetKeyValuePolicy(HashTable* table, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    bool removal;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSetKeyValuePolicy_AlwaysMatchFunctor(table, table->entries, hash, aKey, &removal);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSTSetKeyValuePolicy

// @f4 0x140158f20  shared/formcomponents/TESFileContainer.h:135
uint64_t TESFileArray_Remove(uint64_t, uint64_t);

void TESFileContainer_RemoveLast(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((value2 - 1)) * 8));
    const uint64_t callResult1 = TESFileArray_Remove(value1, value4);
    *reinterpret_cast<uint64_t*>(self) = callResult1;
    return;
}

// @f4 0x140158f50  shared/formcomponents/TESFileContainer.h:143
namespace ns_TESFileContainer_RemoveNonMasters {
    struct TESFileContainer { void* p0;
    void RemoveNonMasters();
};
void* TESFileArray_RemoveNonMasters(void* p);
// Refreshes the held pointer in place when present.
void TESFileContainer::RemoveNonMasters()
{
    if (p0)
        p0 = TESFileArray_RemoveNonMasters(p0);
}
}   // namespace ns_TESFileContainer_RemoveNonMasters

// @f4 0x140158fd0  shared/formcomponents/TESForm.cpp:1980
namespace BSScript {
struct IHandleReaderWriter;
class ObjectBindPolicy;
}
namespace BSScript {
class ObjectBindPolicy {
public:
    void LoadFromBoundInfoBuffer(unsigned __int64, BSScript::IHandleReaderWriter const &, BSStorage const &);
};
}

extern uint8_t BSMemStorage_vftable;
extern int64_t BSTSingletonSDMBase_pinstanceS_GameVM;
uint8_t GameScript_DataFileHandleReaderWriter_ctor(uint8_t *, uint8_t *, uint8_t *);
void BSMemStorage_dtor(uint8_t *);

void BSScript_IHandleReaderWriter_dtor(uint8_t *);

// src: PC_PDB_2019 0x140158fd0
void BSVMLoadTask::Run()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t s58[24];
    struct { uint8_t **f0; uint32_t f1; uint64_t f2; uint8_t f3; uint64_t f4; uint64_t f5; uint64_t f6; } m_s40;

    m_s40.f1 = 0;
    m_s40.f2 = 0;
    m_s40.f3 = 0;
    m_s40.f0 = (uint8_t **)(&BSMemStorage_vftable);
    m_s40.f5 = 0;
    m_s40.f4 = (uint64_t)*(uint32_t *)(self + 0x50);
    this_00 = (uint8_t *)(BSTSingletonSDMBase_pinstanceS_GameVM + 0x288);
    m_s40.f6 = *(uint64_t *)(self + 0x40);
    GameScript_DataFileHandleReaderWriter_ctor (s58,*(uint8_t **)(self + 0x48),(uint8_t *)(BSTSingletonSDMBase_pinstanceS_GameVM + 0x1e0));
    ((BSScript::ObjectBindPolicy *)(this_00))->LoadFromBoundInfoBuffer(*(uint64_t *)(self + 0x58), *(BSScript::IHandleReaderWriter const *)(s58), *(BSStorage const *)((uint8_t *)&m_s40.f0));
    BSScript_IHandleReaderWriter_dtor(s58);
    BSMemStorage_dtor((uint8_t *)&m_s40.f0);
    return;
}

// @f4 0x140159080  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_TESForm {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_TESForm

// @f4 0x1401590e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESForm_3 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_TESForm(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESForm_3(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_TESForm(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_3

// @f4 0x140159230  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESForm_4 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESForm_4(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESForm_BSTScatterTableHeapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_4

// @f4 0x140159380  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESForm_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);


struct InsertHint
{
};

// Hash map keyed by a 32-bit id.
struct IdMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const MapEntry* sentinel;
    void* unk18;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt_TESForm(MapEntry* table, uint32_t hash, const uint32_t& key, void* const& value, InsertHint& hint);
    void BSTScatterTableBase_Rehash_uint_TESForm();
    void BSTScatterTableBase_SetAtImpl_uint_TESForm_BSTScatterTableHeapAllocator(const uint32_t& key, void* const& value);
};

// Inserts the pair, growing the table until the insert succeeds.
void IdMap::BSTScatterTableBase_SetAtImpl_uint_TESForm_BSTScatterTableHeapAllocator(const uint32_t& aKey, void* const& aValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, aKey, 0);
    uint32_t hash = crc;
    InsertHint functor;
    while (!BSTScatterTableKernel_SetAt_TESForm(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_uint_TESForm();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESForm_BSTScatterTableHeapAllocator

// @f4 0x140159410  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESForm_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESForm_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESForm_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESForm_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BSTScatterTableHeapAllocator

// @f4 0x1401594c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_TESForm {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_TESForm

// @f4 0x1401595b0  shared/formcomponents/TESForm.cpp:334
class VisitedObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int GetType();
};

class ObjectVisitor
{
public:
    virtual ~ObjectVisitor();
    virtual int Visit(VisitedObject* object);
};

// Forwards every object except those of type 0x7e to the wrapped visitor.
class SkipTypeVisitor : public ObjectVisitor
{
public:
    virtual int Visit(VisitedObject* object);

    ObjectVisitor* inner;
};

// src: reasoned name (filtering visitor forwarding to an inner visitor)
int SkipTypeVisitor::Visit(VisitedObject* object)
{
    if (object->GetType() != 0x7e) {
        return inner->Visit(object);
    }
    return 1;
}

// @f4 0x140159600  shared/formcomponents/TESForm.cpp:354
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t ObjectTypeFinder_VisitFactory(uint64_t self, uint64_t arFactory)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_16*>(arFactory)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    if (!(static_cast<uint32_t>(callResult1) != value3)) {
        *reinterpret_cast<uint64_t*>(self + 0x10) = arFactory;
        return 0;
    }
    return 1;
}

// @f4 0x140159640  VC/Memory:1442
namespace ns_std_unique_ptr_Delete_BSStorageDefs {
struct StreamBuffer
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Reference
{
    StreamBuffer* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_AutoScrapBuffer_dtor(uint8_t* field);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void std_unique_ptr_Delete_BSStorageDefs(Reference* reference)
{
    StreamBuffer* object = reference->object;
    if (object == NULL)
        return;
    MemoryManager_AutoScrapBuffer_dtor(&object->unknown008);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(object, false);
}
}   // namespace ns_std_unique_ptr_Delete_BSStorageDefs

// @f4 0x1429abe00  shared/formcomponents/TESForm.cpp:482
namespace ns_init_TESForm_AllFormsEditorIDMapLock {
extern uint8_t TESForm_AllFormsEditorIDMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_TESForm_AllFormsEditorIDMapLock(void) {
    return BSReadWriteLock_ctor(&TESForm_AllFormsEditorIDMapLock);
}
}   // namespace ns_init_TESForm_AllFormsEditorIDMapLock

// @f4 0x1429abe10  shared/formcomponents/TESForm.cpp:481
namespace ns_init_TESForm_AllFormsMapLock {
extern uint8_t TESForm_AllFormsMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_TESForm_AllFormsMapLock(void) {
    return BSReadWriteLock_ctor(&TESForm_AllFormsMapLock);
}
}   // namespace ns_init_TESForm_AllFormsMapLock

// @f4 0x1429abe20  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESForm {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESForm();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESForm() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESForm);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESForm

// @f4 0x1429abe50  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESForm {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESForm(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESForm

// @f4 0x1429abe60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm

// @f4 0x1429abe70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm

// @f4 0x1429abe80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm

// @f4 0x1429abe90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm

// @f4 0x1429abea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm

// @f4 0x1429abeb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESForm {
extern float DEG_1_TESForm;
extern float DEG_15_TESForm;

// Derives one global setting from another at startup.
void init_DEG_15_TESForm()
{
    DEG_15_TESForm = DEG_1_TESForm * 15.0f;
}
}   // namespace ns_init_DEG_15_TESForm

// @f4 0x1429abed0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESForm {
extern float DEG_TO_RAD_TESForm;
extern float DEG_1_TESForm;

void init_DEG_1_TESForm()
{
    DEG_1_TESForm = DEG_TO_RAD_TESForm;
}
}   // namespace ns_init_DEG_1_TESForm

// @f4 0x1429abef0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESForm, 0);
}

// @f4 0x1429abf00  shared/formcomponents/TESForm.cpp:7723
namespace ns_init_ReservedUnloadedFormSet {
extern uint8_t atexit_ReservedUnloadedFormSet;
void* atexit_atonexit(void*);

void* init_ReservedUnloadedFormSet(void) {
    return atexit_atonexit(&atexit_ReservedUnloadedFormSet);
}
}   // namespace ns_init_ReservedUnloadedFormSet

// @f4 0x1429abf10  shared/formcomponents/TESForm.cpp:7724
namespace ns_init_ReservedUnloadedFormSetLock {
extern uint8_t ReservedUnloadedFormSetLock;
void* BSReadWriteLock_ctor(void*);

void* init_ReservedUnloadedFormSetLock(void) {
    return BSReadWriteLock_ctor(&ReservedUnloadedFormSetLock);
}
}   // namespace ns_init_ReservedUnloadedFormSetLock

// @f4 0x1429abf80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESForm {
extern float fHk2BSScaleSC_TESForm;
extern float fBS2HkScaleSC_TESForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESForm()
{
    fBS2HkScaleSC_TESForm = 1.0f / fHk2BSScaleSC_TESForm;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESForm

// @f4 0x1429abfa0  bspathfinding/MovementDefines.h:247
extern float DEG_15_TESForm;
extern float fMaxAngleToConsiderForwardC_TESForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESForm()
{
    fMaxAngleToConsiderForwardC_TESForm = DEG_15_TESForm;
}

// @f4 0x1429abfc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESForm {
extern float DEG_1_TESForm;
extern float fSmallAngleS_TESForm;

void init_Movement_Constants_fSmallAngleS_TESForm()
{
    fSmallAngleS_TESForm = DEG_1_TESForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESForm

// @f4 0x1429abfe0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESForm {
extern float DEG_1_TESForm;
extern float fSmallAngleSpeedS_TESForm;

void init_Movement_Constants_fSmallAngleSpeedS_TESForm()
{
    fSmallAngleSpeedS_TESForm = DEG_1_TESForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESForm

// @f4 0x1429ac000  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESForm {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_TESForm;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_TESForm();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_TESForm()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESForm, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESForm);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESForm

// @f4 0x1429ac030  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESForm {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_TESForm[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESForm();

void init_BSScript_Constants_sEmptyStateNameC_TESForm()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESForm, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESForm);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESForm

// @f4 0x1429ac060  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_TESForm {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_TESForm;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_TESForm();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_TESForm()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESForm, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESForm);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_TESForm

// @f4 0x1429ac090  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_TESForm {
struct BSFixedString;
extern BSFixedString sStateVarNameC_TESForm;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_TESForm();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_TESForm()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESForm, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESForm);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESForm

// @f4 0x1429ac0c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_TESForm[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESForm, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm

// @f4 0x1429ac0f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESForm {
extern "C" float fBS2HkScaleSC_TESForm;
extern "C" float vBS2HkScaleSC_TESForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESForm()
{
    float v = fBS2HkScaleSC_TESForm;
    vBS2HkScaleSC_TESForm = v;
    vBS2HkScaleSC_m128_f32_1_TESForm = v;
    vBS2HkScaleSC_m128_f32_2_TESForm = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESForm

// @f4 0x1429ac120  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESForm {
extern "C" float fHk2BSScaleSC_TESForm;
extern "C" float vHk2BSScaleSC_TESForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESForm()
{
    float v = fHk2BSScaleSC_TESForm;
    vHk2BSScaleSC_TESForm = v;
    vHk2BSScaleSC_m128_f32_1_TESForm = v;
    vHk2BSScaleSC_m128_f32_2_TESForm = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESForm

// @f4 0x142b57c10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESForm {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESForm

// @f4 0x142b57c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESForm

// @f4 0x142b57c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESForm

// @f4 0x142b57c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESForm

// @f4 0x142b57ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESForm

// @f4 0x142b57cb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESForm

// @f4 0x142b57cc0
namespace ns_atexit_ReservedUnloadedFormSet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReservedUnloadedFormSet_at_8;
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void *object);

void atexit_ReservedUnloadedFormSet() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&ReservedUnloadedFormSet_at_8); }
}   // namespace ns_atexit_ReservedUnloadedFormSet

// @f4 0x142b57d10
namespace ns_atexit_BSFixedString_QEmptyString_empty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFixedString_QEmptyString_empty;
void BSFixedString_dtor(void *object);

void atexit_BSFixedString_QEmptyString_empty() { BSFixedString_dtor(&BSFixedString_QEmptyString_empty); }
}   // namespace ns_atexit_BSFixedString_QEmptyString_empty

// @f4 0x142b57d20
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESForm {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESForm;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESForm() { BSFixedString_dtor(&sBaseObjectNameC_TESForm); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESForm

// @f4 0x142b57d30
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESForm {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESForm;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESForm() { BSFixedString_dtor(&sEmptyStateNameC_TESForm); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESForm

// @f4 0x142b57d40
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESForm {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESForm;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESForm() { BSFixedString_dtor(&sSelfVarNameC_TESForm); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESForm

// @f4 0x142b57d50
namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESForm {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESForm;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESForm() { BSFixedString_dtor(&sStateVarNameC_TESForm); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESForm

// @f4 0x142b57d60
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESForm;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESForm); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESForm
