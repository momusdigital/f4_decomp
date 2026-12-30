// IXAPO: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS;
struct XAPO_PROCESS_BUFFER_PARAMETERS;
struct XAPO_REGISTRATION_PROPERTIES;
struct tWAVEFORMATEX;

struct IXAPO : public IUnknown
{
public:
    virtual long GetRegistrationProperties(XAPO_REGISTRATION_PROPERTIES **);
    virtual long IsInputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **);
    virtual long IsOutputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **);
    virtual long Initialize(const void *, unsigned int);
    virtual void Reset();
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *);
    virtual void UnlockForProcess();
    virtual void Process(unsigned int, const XAPO_PROCESS_BUFFER_PARAMETERS *, unsigned int, XAPO_PROCESS_BUFFER_PARAMETERS *, int);
    virtual unsigned int CalcInputFrames(unsigned int);
    virtual unsigned int CalcOutputFrames(unsigned int);
};   // 0x8
