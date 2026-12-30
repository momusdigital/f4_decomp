#include "f4_common.h"
#include "BSPointerHandle.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"

// src: PC_PDB_2019 0x14008b660
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: PDB 1.10.155 for the TESForm base of TESBoundObject.
class TESBoundObject : public TESForm
{
};

class ExtraDataList
{
public:
    ReferenceHandle GetContainerReferenceHandle() const throw(); // src: PC_PDB_2019 0x14008b660
};

// src: PC_PDB_2019 0x14000ab60
template <class T>
class NiPointer
{
public:
    T* m_pObject; // src: PDB 1.10.155
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle,
                                NiPointer<T>& result) throw(); // src: PC_PDB_2019 0x14000ab60
};

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID type) throw(); // src: PC_PDB_2019 0x14014f1f0
};

class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool silent, bool queueMessage); // src: PC_PDB_2019 0x140ec2130
        ~ScopedInventoryChangeMessageContext() throw(); // src: PC_PDB_2019 0x140ec2180

    private:
        bool previousSilent; // src: reasoned name for saved inventory message state
        bool previousQueueMessage; // src: reasoned name for saved inventory message state
    };
};

// Q14: The inventory operations use nonthrowing declarations.
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* reference) throw();
bool TESObjectREFR_RemoveInventoryRef(TESObjectREFR* container, TESObjectREFR* item, TESObjectREFR* destination,
                   bool silent) throw();
void TESObjectREFR_MarkAsPickedUp(TESObjectREFR* item) throw();
void TESObjectREFR_AddReferenceItem(TESObjectREFR* container, TESObjectREFR* item, int count) throw();

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...); // src: PC_PDB_2019 0x1404e37d0
    static bool AddToContainerFunction(const SCRIPT_PARAMETER* apParameters,
                                       const char* apCompiledParams, TESObjectREFR* apRefObject,
                                       TESObjectREFR* apContainer, Script* apScript,
                                       ScriptLocals* apScriptLocals, float& afReturnValue,
                                       unsigned int& auiOffset);
};

// src: reasoned name for the reference owned after resolving an inventory container handle
class InventoryContainerReference
{
public:
    explicit InventoryContainerReference(TESObjectREFR* reference) throw() : object(reference) {}
    ~InventoryContainerReference() throw()
    {
        if (object)
            object->DecRefCount();
    }
    operator TESObjectREFR*() const { return object; }

private:
    TESObjectREFR* object;
};

// src: PC_PDB_2019 0x1404fe780
bool Script::AddToContainerFunction(const SCRIPT_PARAMETER* apParameters,
                                    const char* apCompiledParams, TESObjectREFR* apRefObject,
                                    TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, float&,
                                    unsigned int& auiOffset)
{
    // src: PC_PDB_2019 0x1404fe780
    TESObjectREFR* pcontref = nullptr;
    int isilent = 0;
    bool success = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                        apContainer, apScript, apScriptLocals, &pcontref, &isilent))
    {
        // src: PC_PDB_2019 0x1404fe780
        success = true;
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(isilent != 0, false);
        if (apRefObject &&
            TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(
                apRefObject->data.pObjectReference->cFormType)) &&
            pcontref && TESObjectREFR_HasContainer(pcontref))
        {
            // src: PC_PDB_2019 0x1404fe780
            ReferenceHandle hcurrcont = apRefObject->spExtraList.pPtr->GetContainerReferenceHandle();
            NiPointer<TESObjectREFR> currentContainer = { nullptr }; // src: reasoned name for the resolved container
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcurrcont, currentContainer);

            const InventoryContainerReference spcurrcont(currentContainer.m_pObject);
            if (spcurrcont != pcontref)
            {
                if (spcurrcont)
                    TESObjectREFR_RemoveInventoryRef(spcurrcont, apRefObject, pcontref, false);
                else
                {
                    TESObjectREFR_MarkAsPickedUp(apRefObject);
                    TESObjectREFR_AddReferenceItem(pcontref, apRefObject, 1);
                }
            }
        }

    }

    return success;
}
