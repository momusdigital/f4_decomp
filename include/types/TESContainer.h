// TESContainer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"

class BaseFormComponent;
struct CONTAINER_OBJECT_FILE;
class ContainerItemExtra;
class ContainerObject;
class TESForm;
class TESObject;

class TESContainer : public BaseFormComponent
{
public:
    virtual ~TESContainer();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm *);
    void FreeObjectList();
    ContainerObject *AddObject(CONTAINER_OBJECT_FILE *);
    ContainerObject *AddObject(TESObject *, int, ContainerItemExtra *);
    void AddDuplicateObject(ContainerObject *);
    void RemoveContainerObject(ContainerObject *);
    bool HasObject(unsigned int) const;
    bool HasObject(TESObject *) const;
    float GetContainerWeight() const;
    int GetObjectCount(const TESObject *) const;
    static bool ContainerCanHoldType(ENUM_FORM_ID);
    static bool ContainerCanHoldForm(const TESForm *);
    static bool IsGold(const TESObject *);
    void AllocateNewContainerArray(unsigned int);
    void AddToHead(ContainerObject *);

    ContainerObject **pContainerObjectsA;   // 0x8
    unsigned int uiNumContainerObjects;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    char Compare(ContainerObject *, ContainerObject *);
    ContainerObject **QContainerObjectsA(unsigned int &);
};   // 0x18
