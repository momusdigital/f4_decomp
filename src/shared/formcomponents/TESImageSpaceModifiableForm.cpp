// Functions of shared/formcomponents/TESImageSpaceModifiableForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <string.h>
#include "shared/PolymorphicObject.h"
#include "BaseFormComponent.h"

// @f4 0x14015af70  shared/formcomponents/TESImageSpaceModifiableForm.cpp:31
extern void* TESImageSpaceModifiableForm_vftable[];

void** TESImageSpaceModifiableForm_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESImageSpaceModifiableForm_vftable;
	return apThis;
}

// @f4 0x14015af90  shared/formcomponents/TESImageSpaceModifiableForm.cpp:37
void TESImageSpaceModifiableForm_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x14015afa0  shared/formcomponents/TESImageSpaceModifiableForm.cpp:43
// Does nothing (an empty override or callback).
void TESImageSpaceModifiableForm_ClearDataComponent()
{
}

// @f4 0x14015afb0  shared/formcomponents/TESImageSpaceModifiableForm.cpp:60
struct File;

struct TESForm {
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
};

struct Object {
    uint64_t unk00;
    uint64_t formRef;
};

extern "C" uint8_t TESForm_RTTI_Type_Descriptor;
extern "C" uint8_t TESImageSpaceModifier_RTTI_Type_Descriptor;

File* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t& formId, File* file);
void* TESForm_GetFormByNumericID(uint32_t formId);

void TESImageSpaceModifiableForm_InitComponent(Object* obj, TESForm* apOwner)
{
    if (obj->formRef != 0)
    {
        uint32_t formId = (uint32_t)obj->formRef;
        if (apOwner != 0)
        {
            TESForm_AddCompileIndex(formId, TESForm_GetFile(apOwner, -1));
        }
        void* cast = __RTDynamicCast(TESForm_GetFormByNumericID(formId), 0, &TESForm_RTTI_Type_Descriptor, &TESImageSpaceModifier_RTTI_Type_Descriptor, 0);
        obj->formRef = (uint64_t)cast;
        if (cast == 0 && apOwner != 0)
            apOwner->GetFormEditorIDLength();
    }
}

// @f4 0x14015b040  shared/formcomponents/TESImageSpaceModifiableForm.cpp:95
class TESImageSpaceModifiableForm:public BaseFormComponent{public:void* imageSpace;void CopyComponent(BaseFormComponent*);};void TESImageSpaceModifiableForm::CopyComponent(BaseFormComponent* apCopyFC){TESImageSpaceModifiableForm* other=dynamic_cast<TESImageSpaceModifiableForm*>(apCopyFC);if(other)imageSpace=other->imageSpace;}

// @f4 0x14015b090
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESImageSpaceModifiableForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BaseFormComponent_vftable;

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
