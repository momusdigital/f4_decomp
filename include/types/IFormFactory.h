// IFormFactory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"

class TESForm;

class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual TESForm *Create();
    virtual const char *GetFormName() const;
    virtual ENUM_FORM_ID GetFormID() const;
    virtual const char *GetObjectName() const;
    virtual int GetObjectType() const;
    virtual int GetObjectCategory() const;
    virtual void *GetPropertyBridge() const;
    static IFormFactory *GetFormFactory(unsigned char);
    static void RegisterFormFactory(unsigned char, IFormFactory *);
    static void UnregisterFormFactory(unsigned char);
};   // 0x8
