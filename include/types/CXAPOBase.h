// CXAPOBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IXAPO.h"

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS;
struct XAPO_REGISTRATION_PROPERTIES;
struct _GUID;
struct tWAVEFORMATEX;

class CXAPOBase : public IXAPO
{
public:
    virtual long ValidateFormatDefault(tWAVEFORMATEX *, int);
    virtual ~CXAPOBase();
    long ValidateFormatPair(const tWAVEFORMATEX *, tWAVEFORMATEX *, int);
    void ProcessThru(void *, float *, unsigned int, unsigned short, unsigned short, int);
    virtual long QueryInterface(const _GUID &, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long GetRegistrationProperties(XAPO_REGISTRATION_PROPERTIES **);
    virtual long IsInputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **);
    virtual long IsOutputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **);
    virtual long Initialize(const void *, unsigned int);
    virtual void Reset();
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *);
    virtual void UnlockForProcess();
    virtual unsigned int CalcInputFrames(unsigned int);
    virtual unsigned int CalcOutputFrames(unsigned int);

    const XAPO_REGISTRATION_PROPERTIES *m_pRegistrationProperties;   // 0x8
    void *m_pfnMatrixMixFunction;   // 0x10
    float *m_pfl32MatrixCoefficients;   // 0x18
    unsigned int m_nSrcFormatType;   // 0x20
    int m_fIsScalarMatrix;   // 0x24
    int m_fIsLocked;   // 0x28
    long m_lReferenceCount;   // 0x2c
};   // 0x30
