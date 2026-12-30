// Functions of Havok/behavior/behavior/behaviorgraph/IBehaviorGraphSymbolSwapSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4d80  Havok/behavior/behavior/behaviorgraph/IBehaviorGraphSymbolSwapSingleton.cpp:27
struct hkbBehaviorGraph;

struct Manager
{
    virtual void unk00();
    virtual void OnCloneImpl();
    virtual void OnSubBehaviorActivateImpl();
    virtual void OnSubBehaviorDeactivateImpl();
    virtual uint32_t Adjust(hkbBehaviorGraph* source, hkbBehaviorGraph* target, uint32_t value); // slot 4
};

struct hkbSymbolIdMap
{
    virtual void unk00();
    virtual void unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual uint32_t Adjust(uint32_t value); // slot 4
};

extern Manager* IBehaviorGraphSymbolSwapSingleton_pInstance;

struct hkbBehaviorGraph
{
    uint32_t IBehaviorGraphSymbolSwapSingleton_GetExternalEventID(hkbBehaviorGraph* target, uint32_t value);

    uint8_t             unk000[0x30];
    void*               m_userData;   // 0x30
    uint8_t             unk038[0xB8];
    hkbSymbolIdMap* m_eventIdMap; // 0xF0
    uint8_t             unk0F8[0xB2];
    bool                m_isActive;  // 0x1AA
};

// Adjusts the value through the manager when both objects take part, otherwise through the target's modifier.
uint32_t hkbBehaviorGraph::IBehaviorGraphSymbolSwapSingleton_GetExternalEventID(hkbBehaviorGraph* arLocalTemplate, uint32_t aiInternalID)
{
    Manager* manager = IBehaviorGraphSymbolSwapSingleton_pInstance;
    if (manager && m_isActive && this != arLocalTemplate && arLocalTemplate->m_userData)
    {
        return manager->Adjust(this, arLocalTemplate, aiInternalID);
    }
    hkbSymbolIdMap* modifier = arLocalTemplate->m_eventIdMap;
    if (!modifier)
    {
        return aiInternalID;
    }
    return modifier->Adjust(aiInternalID);
}

// @f4 0x1418a4de0  Havok/behavior/behavior/behaviorgraph/IBehaviorGraphSymbolSwapSingleton.cpp:17
// src: RTTI
class IBehaviorGraphSymbolSwapSingleton
{
public:
    IBehaviorGraphSymbolSwapSingleton() {}
    virtual ~IBehaviorGraphSymbolSwapSingleton();

    void IBehaviorGraphSymbolSwapSingleton_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IBehaviorGraphSymbolSwapSingleton::IBehaviorGraphSymbolSwapSingleton_dtor()
{
    this->IBehaviorGraphSymbolSwapSingleton::IBehaviorGraphSymbolSwapSingleton();
}
