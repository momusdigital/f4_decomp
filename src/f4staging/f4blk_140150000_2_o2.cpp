// src/f4staging/f4blk_140150000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include <stdlib.h>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140152030
namespace f4m_140152030 {
class TESForm;
void FUN_140152030(uint8_t *self);
class TESForm {
public:
    void RemoveFromDataStructures();
    static void ReleaseFormDataStructures();
};

extern uint8_t DAT_142c4bf38;
extern uint8_t DAT_142c59758;
extern int DAT_1458d36c4;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_140152030(uint8_t *self)
{
    struct { uint32_t v; } w_v1;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142c59758);
    w_v1.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    ((TESForm *)(self))->RemoveFromDataStructures();
    DAT_1458d36c4 = DAT_1458d36c4 + -1;
    if (DAT_1458d36c4 == 0) {
        TESForm::ReleaseFormDataStructures();
    }
    DAT_146a8c9c0 = w_v1.v;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c4bf38);
    return;
}
}   // namespace f4m_140152030

// @f4 0x1401520b0
namespace f4m_1401520b0 {
class DispatchInterface1401520b0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

extern uint8_t DAT_1458d36c3;
extern unsigned char DAT_1458d3bf0[];
extern unsigned char DAT_142c52d90[];

uint64_t FUN_1401520b0(uint8_t arg1)
{
    const uint8_t value101 = DAT_1458d36c3;
    if (!(value101 != 0)) {
        FUN_142936d38(reinterpret_cast<uintptr_t>(DAT_1458d3bf0), 0, 0x4f8);
        DAT_1458d36c3 = 1;
    }
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(arg1)) >= 0x9f)) {
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_1458d3bf0) + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg1)))) * 8));
        if (!(value601 == 0)) {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value601);
            return reinterpret_cast<DispatchInterface1401520b0_52*>(value601)->Invoke();
        } else {
            return reinterpret_cast<uintptr_t>(DAT_142c52d90);
        }
    } else {
        return reinterpret_cast<uintptr_t>(DAT_142c52d90);
    }
}
}   // namespace f4m_1401520b0

// @f4 0x140152130
namespace f4m_140152130 {
// Does nothing (an empty override or callback).
void FUN_140152130()
{
}
}   // namespace f4m_140152130

// @f4 0x140152140
namespace f4m_140152140 {
// Does nothing (an empty override or callback).
void FUN_140152140()
{
}
}   // namespace f4m_140152140

// @f4 0x140152220
namespace f4m_140152220 {
// Does nothing (an empty override or callback).
void FUN_140152220()
{
}
}   // namespace f4m_140152220

// @f4 0x140152230
namespace f4m_140152230 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59(void*);
};

extern char DAT_142c4bb83[];

void FUN_140152230(Object* apThis)
{
	apThis->V59(DAT_142c4bb83);
}
}   // namespace f4m_140152230

// @f4 0x140152250
namespace f4m_140152250 {
// src: PC_PDB_2019 0x140152250

extern char DAT_142c4bb83;
extern uint32_t DAT_1458d0698;
extern char DAT_1458d0690;
extern char DAT_142b543e0;

void FUN_140159770(void* p);
void FUN_140147480(void* p);
void FUN_1401474c0(void* p, void* obj);
void FUN_140147b00(void* p);
void FUN_1401474b0(void* p);
void FUN_1401b2d50(void* p1, void* p2);
void FUN_142936bcc(void* p);
void FUN_140159b90(void* obj, void* p);

class TESForm
{
public:
    virtual void unk00();            
    virtual void unk08();            
    virtual void unk10();            
    virtual void unk18();            
    virtual void unk20();            
    virtual void unk28();            
    virtual void unk30();            
    virtual void unk38();            
    virtual void unk40();            
    virtual void unk48();            
    virtual void unk50();            
    virtual void unk58();            
    virtual void unk60();            
    virtual void unk68();            
    virtual void unk70();            
    virtual void unk78();            
    virtual void unk80();            
    virtual void unk88();            
    virtual void unk90();            
    virtual void unk98();            
    virtual void unka0();            
    virtual void unka8();            
    virtual void unkb0();            
    virtual void unkb8();            
    virtual void unkc0();            
    virtual void unkc8();            
    virtual void unkd0();            
    virtual void unkd8();            
    virtual void unke0();            
    virtual void unke8();            
    virtual void unkf0();            
    virtual void unkf8();            
    virtual void unk100();           
    virtual void unk108();           
    virtual void unk110();           
    virtual void unk118();           
    virtual void unk120();           
    virtual void unk128();           
    virtual void unk130();           
    virtual void unk138();           
    virtual void unk140();           
    virtual void unk148();           
    virtual void unk150();           
    virtual void unk158();           
    virtual void unk160();           
    virtual void unk168();           
    virtual void unk170();           
    virtual void unk178();           
    virtual void unk180();           
    virtual void unk188();           
    virtual void unk190();           
    virtual void unk198();           
    virtual void unk1a0();           
    virtual void unk1a8();           
    virtual void unk1b0();           
    virtual void unk1b8();           
    virtual void unk1c0();           
    virtual void unk1c8();           
    virtual void unk1d0();           
    virtual void unk1d8(void* arg);  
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
        FUN_140159770(&this->field20);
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
        this->unk1d8(&DAT_142c4bb83);
        break;
    default:
    {
        FormComponentCollection components;
        FUN_140147480(&components);
        FUN_1401474c0(&components, this);
        FUN_140147b00(&components);
        FUN_1401474b0(&components);
        break;
    }
    }
    if ((DAT_1458d0698 & 1) == 0)
    {
        DAT_1458d0698 |= 1;
        FUN_1401b2d50(&DAT_1458d0690, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b543e0);
    }
    FUN_140159b90(this, &DAT_1458d0690);
}
}   // namespace f4m_140152250

// @f4 0x140152370
namespace f4m_140152370 {
typedef uint32_t (*FUN_140152370_Handler)(void* context, uint32_t value);
extern FUN_140152370_Handler DAT_1458d36f0[]; // handlers by type

// Reasoned: runs the handler registered for the type, or returns 0.
uint32_t FUN_140152370(void* context, uint32_t type, uint32_t value)
{
    FUN_140152370_Handler handler = DAT_1458d36f0[type];
    if (handler)
        return handler(context, value);
    return 0;
}
}   // namespace f4m_140152370

// @f4 0x140152520
namespace f4m_140152520 {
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

int FUN_140152520(TESForm* form) {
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
}   // namespace f4m_140152520

// @f4 0x140152770
namespace f4m_140152770 {
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* pString;
};

extern const char* FUN_140053f30(const char* apString1, const char* apString2) throw();  // BSstristr
extern int FUN_1400431d0(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...) throw();  // BSsprintf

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
        FUN_1400431d0(apBuf, auiBufSize, apBaseID);
    else
    {
        unsigned int uiCounterDigits = auiMinCounterDigits;
        bool bIncludeDuplicate = abIncludeDuplicate;
        if (FUN_140053f30(apBaseID, "DUPLICATE"))
            bIncludeDuplicate = false;

        char cbaseID[260];
        FUN_1400431d0(cbaseID, sizeof(cbaseID), "%s", apBaseID);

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
            FUN_1400431d0(apBuf, auiBufSize, cformat, cbaseID, pDuplicate, uiCounter);
        } while (GetFormByEditorID(apBuf));
    }
}
}   // namespace f4m_140152770

// @f4 0x140152950
namespace f4m_140152950 {
extern void* DAT_145a73360;
bool FUN_140cdcee0(void* manager, void* a, int b, void* c);

bool FUN_140152950(void* a, int b)
{
    void* manager = DAT_145a73360;
    if (manager != NULL)
    {
        return FUN_140cdcee0(manager, a, b, NULL);
    }
    return false;
}
}   // namespace f4m_140152950

// @f4 0x140152980
namespace f4m_140152980 {
// name: forwards to global manager when registered (no map names)

extern void* DAT_145a73360;

void FUN_140cdcee0(void* manager, void* arg, uint32_t value, bool flag);

// src: reasoned name (forwards to the manager when one is registered)
void NotifyRegisteredManager_140152980(void* arg, uint32_t value)
{
    void* manager = DAT_145a73360;
    if (manager) {
        FUN_140cdcee0(manager, arg, value, true);
    }
}
}   // namespace f4m_140152980

// @f4 0x1401529b0
namespace f4m_1401529b0 {
// Removes change flags from a form: the save-load system's change records drop them, when that system exists.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESForm;

// Private stand-ins until include/ has the types; the global and its function keep their placeholder names.
extern void* DAT_145a73360;   // the save-load system's change records
void FUN_140cdd010(void* changes, TESForm* form, uint32_t changeFlags);   // drops the form's change flags there

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void FUN_1401529b0(uint32_t changeFlags);   // TESForm::RemoveChange (src: CommonLibF4 TESForms.h, slot 0x0E)
};

void TESForm::FUN_1401529b0(uint32_t changeFlags)
{
    if (DAT_145a73360)
        FUN_140cdd010(DAT_145a73360, this, changeFlags);
}
}   // namespace f4m_1401529b0

// @f4 0x1401529e0
namespace f4m_1401529e0 {
// Always false (a trivial override).
bool FUN_1401529e0()
{
    return false;
}
}   // namespace f4m_1401529e0

// @f4 0x1401529f0
namespace f4m_1401529f0 {
// Always true (a trivial override).
bool FUN_1401529f0()
{
    return true;
}
}   // namespace f4m_1401529f0

// @f4 0x140152a00
namespace f4m_140152a00 {
struct FormSaveBuffer;
void FUN_140d0a110(FormSaveBuffer* buffer, uint32_t capacity);

struct FormSaveBuffer
{
    void* saveContext;
    char* data;
    uint32_t capacity;
    uint32_t cursor;
    uint16_t recordChangeFlags;
    uint8_t componentChangeFlags;
    uint8_t formChangeFlags;

    template<class Value>
    void Write(Value value)
    {
        uint32_t end = cursor + sizeof(Value);
        if (end > capacity)
        {
            FUN_140d0a110(this, end);
        }
        *reinterpret_cast<Value*>(data + cursor) = value;
        cursor = end;
    }
};

struct AlchemyItem
{
    void* vtable;
    void* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;

    void FUN_140152a00(FormSaveBuffer* buffer) const;
};

void AlchemyItem::FUN_140152a00(FormSaveBuffer* buffer) const
{
    if (buffer->formChangeFlags & 1)
    {
        buffer->Write(flags);
        buffer->Write(loadState);
    }
}
}   // namespace f4m_140152a00

// @f4 0x140152a90
namespace f4m_140152a90 {
struct LoadBuffer
{
	void FUN_140d06e20(void* a_data, uint32_t a_size, uint32_t a_elementSize);  // read data

	uint8_t  unk00[0x40];
	uint32_t changeFlags;  // 40
};

class Form
{
public:
	virtual void Unk00();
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
	virtual void SetDelete(uint32_t a_deleted);  // 68
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void* Get3D() const;  // 198

	void FUN_140152a90(LoadBuffer* a_buffer);

	bool IsInitiallyDisabled() const { return ((formFlags >> 22) & 1) != 0; }

	uint64_t unk08;      // 08
	uint32_t formFlags;  // 10
	uint32_t formID;     // 14
	uint16_t unk18;      // 18
};

void Form::FUN_140152a90(LoadBuffer* a_buffer)
{
	if (a_buffer->changeFlags & 1) {
		uint32_t flags = 0;
		a_buffer->FUN_140d06e20(&flags, 4, 4);
		uint16_t lowFlags = 0;
		a_buffer->FUN_140d06e20(&lowFlags, 2, 2);
		unk18 = (unk18 & 0xFFC0) | (lowFlags & 0x3F);
		if (Get3D()) {
			bool wasDisabled = IsInitiallyDisabled();
			formFlags = (formFlags & ~0xD12860) | (flags & 0xD12860);
			if (wasDisabled && !IsInitiallyDisabled()) {
				formFlags |= 0x400000;
				if (Get3D())
					SetDelete(1);
			}
		} else {
			formFlags = (formFlags & ~0x10860) | (flags & 0x10860);
		}
	}
}
}   // namespace f4m_140152a90

// @f4 0x140152b90
namespace f4m_140152b90 {
// Does nothing (an empty override or callback).
void FUN_140152b90()
{
}
}   // namespace f4m_140152b90

// @f4 0x140152ba0
namespace f4m_140152ba0 {
// Does nothing (an empty override or callback).
void FUN_140152ba0()
{
}
}   // namespace f4m_140152ba0

// @f4 0x140152bb0
namespace f4m_140152bb0 {
// Does nothing (an empty override or callback).
void FUN_140152bb0()
{
}
}   // namespace f4m_140152bb0

// @f4 0x140152bc0
namespace f4m_140152bc0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

class Form;

struct FormLoader
{
	FormLoader* FUN_140147480();  // construct
	void FUN_1401474b0();  // destroy
	void FUN_1401474c0(Form* a_form);
	void FUN_140147bd0(Form* a_form);

	uint64_t raw[0x2E];
};

class Form
{
public:
	virtual void Unk00();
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
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void InitItemImpl();  // B0

	void FUN_140152bc0();

	bool IsInitialized() const { return ((flags >> 3) & 1) != 0; }

	uint64_t unk08;  // 08
	uint32_t flags;  // 10
};

// Loads the form if needed, then lets it finish its own setup.
void Form::FUN_140152bc0()
{
	AllocContext context(0x62);
	if (!IsInitialized()) {
		FormLoader loader;
		loader.FUN_140147480();
		loader.FUN_1401474c0(this);
		loader.FUN_140147bd0(this);
		loader.FUN_1401474b0();
	}
	InitItemImpl();
	flags |= 8;
	context.Restore();
}
}   // namespace f4m_140152bc0

// @f4 0x140152c60
namespace f4m_140152c60 {
// FUN_140152c60: 40 bytes.
// Looks the id up through FUN_140152c90; on a hit it returns the byte
// stored at offset 0x1a of the record, and on a miss it defers to
// FUN_140132f90 with the same id. The record type is not in the shared
// headers yet, so only the fields this function touches are declared.

struct LookupRecord
{
    void* f00;
    void* f08;
    void* f10;
    unsigned short f18;
    unsigned char field1A;
};

LookupRecord* FUN_140152c90(int id);
unsigned char FUN_140132f90(int id);

unsigned char FUN_140152c60(int id)
{
    LookupRecord* record = FUN_140152c90(id);
    if (record != nullptr)
    {
        return record->field1A;
    }
    return FUN_140132f90(id);
}
}   // namespace f4m_140152c60

// @f4 0x140152c90
namespace f4m_140152c90 {
// src: PC_PDB_2019 0x140152c90
// Shared/FormComponents/TESForm.cpp
// Looks up a form by its numeric form ID in the global form table.

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int m_unk00;   // +0x00
    unsigned int m_unk04;   // +0x04
};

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

extern FormTable* DAT_1458d36c8;
extern BSReadWriteLock DAT_1458d4130;

TESForm* TESForm::GetFormByNumericID(unsigned int aiSearchID)
{
    bool found = false;

    DAT_1458d4130.LockForRead();

    TESForm* pForm = nullptr;
    FormTable* pTable = DAT_1458d36c8;
    if (pTable)
        found = pTable->GetAtImpl(aiSearchID, pForm);
    if (!found)
        pForm = nullptr;

    DAT_1458d4130.UnlockRead();
    return pForm;
}
}   // namespace f4m_140152c90

// @f4 0x140152d40
namespace f4m_140152d40 {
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
extern "C" unsigned int DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" void DAT_142b57d10();
extern "C" FormMap* DAT_1458d36d0;
extern "C" BSReadWriteLock DAT_1458d4138;

BSFixedString* FUN_141b41d40(BSFixedString* apThis, const char* apText);
void FUN_141b41e60(BSFixedString* apThis);
const char* FUN_141b41fe0(BSFixedString const* apThis);
void FUN_141b10930(BSReadWriteLock* apThis);
void FUN_141b10bf0(BSReadWriteLock* apThis);
void FUN_142936bcc(void* apFn);

// src: PC_PDB_2019 0x140152d40
TESForm* TESForm::GetFormByEditorID(BSFixedString const& arSearchID)
{
    uint64_t uiResult = 0;

    if (FUN_141b41fe0(&arSearchID))
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }

        if (arSearchID.pData != DAT_1458d4170.pData)
        {
            if (DAT_1458d36d0)
            {
                FUN_141b10930(&DAT_1458d4138);

                const char* pText = FUN_141b41fe0(&arSearchID);
                FormMap* pMap = DAT_1458d36d0;
                BSFixedString kKey;
                BSFixedString* pKey = FUN_141b41d40(&kKey, pText);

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

                FUN_141b41e60(&kKey);
                FUN_141b10bf0(&DAT_1458d4138);
            }
        }
    }

    return (TESForm*)uiResult;
}
}   // namespace f4m_140152d40

// @f4 0x140152e70
namespace f4m_140152e70 {
// A temporary BSFixedString: constructed by FUN_141b41dc0 (which returns the string), destroyed by FUN_141b41e60.
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

BSFixedString_FUN_141b41e60* FUN_141b41dc0(BSFixedString_FUN_141b41e60* self, const char* string) throw();
void* FUN_140152d40(BSFixedString_FUN_141b41e60* name) throw();

// Looks something up by a temporary BSFixedString made from the name.
void* FUN_140152e70(const char* name)
{
    BSFixedString_FUN_141b41e60 temporary;
    void* result = FUN_140152d40(FUN_141b41dc0(&temporary, name));
    return result;
}
}   // namespace f4m_140152e70

// @f4 0x140152eb0
namespace f4m_140152eb0 {
extern "C" void* FUN_141b41d40(void* self, void* arg);
extern "C" void* FUN_140152d40(void* self);
extern "C" void FUN_141b41e60(void* self);

extern "C" void* FUN_140152eb0(void* self)
{
    void* arg;
    void* p = FUN_141b41d40(&arg, self);
    void* result = FUN_140152d40(p);
    FUN_141b41e60(&arg);
    return result;
}
}   // namespace f4m_140152eb0

// @f4 0x140152ef0
namespace f4m_140152ef0 {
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

extern BSReadWriteLock DAT_1458d4140;
extern BSTScatterTableKernel<UIntTraits> DAT_1436d7740;

// src: PC_PDB_2019 0x140152ef0
void TESForm::ReserveUnloadedFormID(unsigned int aID)
{
    DAT_1458d4140.LockForWrite();
    DAT_1436d7740.Insert(aID);
    DAT_1458d4140.UnlockWrite();
}
}   // namespace f4m_140152ef0

// @f4 0x140152fb0
namespace f4m_140152fb0 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern BSReadWriteLock DAT_1458d4140;
extern "C" void FUN_141b109b0(BSReadWriteLock* lock);
extern "C" void FUN_141b10c00(BSReadWriteLock* lock);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t maxCount);

static inline uint32_t HashKey(uint32_t aID) {
    uint32_t hash;
    FUN_141b107a0(&hash, aID, 0);
    return hash;
}

struct FormHashEntry {
    uint32_t key;
    uint32_t reserved04;
    FormHashEntry* next;
};

extern FormHashEntry* DAT_1436d7760;
extern uint32_t DAT_1436d7744;
extern FormHashEntry* DAT_1436d7750;
extern uint32_t DAT_1436d7748;

// src: PC_PDB_2019 0x140152fb0
void fn_140152fb0(uint32_t aID) {
    FUN_141b109b0(&DAT_1458d4140);
    uint32_t hash = HashKey(aID);
    FormHashEntry* table = DAT_1436d7760;
    if (table) {
        FormHashEntry* cur = &table[hash & (DAT_1436d7744 - 1)];
        if (cur->next) {
            FormHashEntry* sentinel = DAT_1436d7750;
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
                    ++DAT_1436d7748;
                    FUN_141b10c00(&DAT_1458d4140);
                    return;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != sentinel);
            FUN_141b10c00(&DAT_1458d4140);
            return;
        }
    }
    FUN_141b10c00(&DAT_1458d4140);
}
}   // namespace f4m_140152fb0
