// PackageCreator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"
#include "types/IFormFactory.h"

class TESForm;

class PackageCreator : public IFormFactory
{
public:
    virtual ~PackageCreator();
    virtual TESForm *Create();
    virtual const char *GetFormName() const;
    virtual ENUM_FORM_ID GetFormID() const;
    virtual int GetObjectType() const;
    virtual int GetObjectCategory() const;
    virtual const char *GetObjectName() const;
};   // 0x8
