// Functions of bsshader/shaders/BSEffectShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1427cb5a0  bsshader/shaders/BSEffectShaderProperty.cpp:408
// src: PC_PDB_2019 0x1427cb5a0

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString& operator=(const BSFixedString& arRHS) throw();
    static const BSFixedString& QEmptyString() throw();
private:
    void* m_pData;
};

class NiRefObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    volatile long m_iRefCount;
};

class BSShaderMaterial
{
public:
    virtual void Unk_00();
    virtual void Create();
    virtual void CopyMembers();
    virtual void ComputeCRC32();
    char m_00[0x30];
    unsigned int m_38;
    unsigned int m_3c;
    unsigned int m_40;
    unsigned int m_44;
    char m_48[0x20];
    NiRefObject* m_sp68;
    NiRefObject* m_sp70;
    char m_78[0x8];
    unsigned int m_80;
    char m_84[0xc];
    BSFixedString m_str90;
    BSFixedString m_str98;
    BSFixedString m_strA0;
    char m_A8[0x08];
    unsigned int m_B0;
};

class BSShaderProperty
{
public:
    virtual void Unk_Property00();
    char m_00[0x28];
    unsigned __int64 m_uiFlags;
    char m_38[0x20];
    BSShaderMaterial* m_pMaterial;
};

class BSEffectShaderProperty : public BSShaderProperty
{
public:
    virtual void ClearUnusedMaterialValues();
};

extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" const char str_empty[];
extern "C" unsigned int NiColorA_WHITE;
extern "C" unsigned int NiColorA_WHITE_g;
extern "C" unsigned int NiColorA_WHITE_b;
extern "C" unsigned int NiColorA_WHITE_a;
extern "C" int atexit(void (__cdecl*)(void)) throw();

void BSEffectShaderProperty::ClearUnusedMaterialValues()
{
    struct __declspec(align(16)) Aligned { char b[16]; } aligned;
    void* pAligned = &aligned;
    BSShaderMaterial* pMaterial = m_pMaterial;
    unsigned __int64 uiFlags = m_uiFlags;
    (void)pAligned;

    if ((uiFlags & 0x80) > 0)
        goto skip_main;
    {
        pMaterial->m_B0 = 0;

        NiRefObject* pOld = pMaterial->m_sp68;
        if (pOld)
        {
            pMaterial->m_sp68 = 0;
            if (_InterlockedDecrement(&pOld->m_iRefCount) == 0)
                pOld->DeleteThis();
        }

        pOld = pMaterial->m_sp70;
        if (pOld)
        {
            pMaterial->m_sp70 = 0;
            if (_InterlockedDecrement(&pOld->m_iRefCount) == 0)
                pOld->DeleteThis();
        }

        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        pMaterial->m_str98 = BSFixedString_QEmptyString_empty;

        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        pMaterial->m_strA0 = BSFixedString_QEmptyString_empty;
    }
skip_main:

    if ((m_uiFlags & 0x10) > 0 || (m_uiFlags & 0x20) > 0)
        goto skip_str90;
    pMaterial->m_str90 = BSFixedString::QEmptyString();
skip_str90:

    if ((m_uiFlags & 0x40) > 0 || (m_uiFlags & 0x100) > 0)
        goto skip_colors;
    pMaterial->m_38 = NiColorA_WHITE;
    pMaterial->m_3c = NiColorA_WHITE_g;
    pMaterial->m_40 = NiColorA_WHITE_b;
    pMaterial->m_44 = NiColorA_WHITE_a;
skip_colors:

    if ((m_uiFlags & 0x40000000) > 0)
        goto done;
    pMaterial->m_80 = 0;
done:
    ;
}
