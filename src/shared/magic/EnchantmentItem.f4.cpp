// Functions of shared/magic/EnchantmentItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "types/TESObject.h"
#include "types/TESFullName.h"
#include "types/BGSKeyword.h"
#include "types/BGSKeywordForm.h"
#include "types/EffectSetting.h"
#include "shared/QueuedFile.h"
#include "types/BGSListForm.h"

// @f4 0x140073440  shared/magic/EnchantmentItem.cpp:42
namespace ns_EnchantmentItem_ctor {
class TESBoundObject : public TESObject {unsigned char boundLayout[72];};
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {};
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
    EffectArray listOfEffects;
    int iHostileCount;
    EffectSetting* pAVEffectSetting;
    unsigned int uiPreloadCount;
    QueuedFile* spPreloadedItem;
public:
    class Data {public: int iCostOverride;unsigned int iFlags;Data() : iCostOverride(-1) {}};
    MagicItem();
    virtual void InitializeData();
};
class EnchantmentItem : public MagicItem
{
public:
    class Data : public MagicItem::Data
    {
    public:
        int eCastingType, iChargeOverride, eDelivery, eSpellType;
        float fChargeTime;
        EnchantmentItem* pBaseEnchantment;
        BGSListForm* pWornRestrictions;
        Data() {iChargeOverride=-1;eSpellType=6;eCastingType=3;eDelivery=5;fChargeTime=0;}

    } data;
    EnchantmentItem();
    virtual ~EnchantmentItem();
    virtual void InitializeData()
    {
        data.iCostOverride=-1;
        data.iChargeOverride=-1;
        data.eCastingType=3;
        data.iFlags=0;
        (&data.eDelivery)[0]=5;

        data.fChargeTime=0;
        data.pBaseEnchantment=0;
        data.pWornRestrictions=0;
        MagicItem::InitializeData();
    }
};
// src: PC_PDB_2019 0x140073440
#ifdef __clang__
EnchantmentItem::EnchantmentItem() {data.eSpellType=6;cFormType=24;MagicItem::InitializeData();}
#else
EnchantmentItem::EnchantmentItem() {data.eSpellType=6;cFormType=24;InitializeData();}
#endif

}   // namespace ns_EnchantmentItem_ctor

// @f4 0x142b53130
namespace ns_atexit_sEnchantmentFactory {
// Destroys the global ConcreteFormFactory<EnchantmentItem, 24>: clears the factory slot of form type 24 (0x18), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class EnchantmentItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for EnchantmentItem (form type 24).
extern ConcreteFormFactory<EnchantmentItem, 24> sEnchantmentFactory;

// Destroys the global factory at shutdown.
void atexit_sEnchantmentFactory()
{
    sEnchantmentFactory.ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sEnchantmentFactory
