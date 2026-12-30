// IPropertyBag2: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct IErrorLog;
struct IUnknown;
struct tagPROPBAG2;
struct tagVARIANT;

struct IPropertyBag2 : public IUnknown
{
public:
    virtual long Read(unsigned long, tagPROPBAG2 *, IErrorLog *, tagVARIANT *, long *);
    virtual long Write(unsigned long, tagPROPBAG2 *, tagVARIANT *);
    virtual long CountProperties(unsigned long *);
    virtual long GetPropertyInfo(unsigned long, unsigned long, tagPROPBAG2 *, unsigned long *);
    virtual long LoadObject(const wchar_t *, unsigned long, IUnknown *, IErrorLog *);
};   // 0x8
