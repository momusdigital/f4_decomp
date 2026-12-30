#pragma once
// The members of CXAPOBase by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CXAPOBase
{
    char pad00[0x8];
    void *m_pRegistrationProperties;   // 0x08
    void *m_pfnMatrixMixFunction;   // 0x10
    void *m_pfl32MatrixCoefficients;   // 0x18
    unsigned int m_nSrcFormatType;   // 0x20
    int m_fIsScalarMatrix;   // 0x24
    int m_fIsLocked;   // 0x28
    long m_lReferenceCount;   // 0x2c
};
}
