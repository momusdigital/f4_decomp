// NiAlphaProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiTFlags.h"
#include "types/NiProperty.h"

class NiCloningProcess;
class NiObject;
class NiProperty;
class NiRTTI;

class NiAlphaProperty : public NiProperty
{
public:
    // src: PC_PDB_2019
    enum AlphaFunction
    {
        ALPHA_ONE,
        ALPHA_ZERO,
        ALPHA_SRCCOLOR,
        ALPHA_INVSRCCOLOR,
        ALPHA_DESTCOLOR,
        ALPHA_INVDESTCOLOR,
        ALPHA_SRCALPHA,
        ALPHA_INVSRCALPHA,
        ALPHA_DESTALPHA,
        ALPHA_INVDESTALPHA,
        ALPHA_SRCALPHASAT,
        ALPHA_MAX_MODES,
    };

    // src: PC_PDB_2019
    enum TestFunction
    {
        TEST_ALWAYS,
        TEST_LESS,
        TEST_EQUAL,
        TEST_LESSEQUAL,
        TEST_GREATER,
        TEST_NOTEQUAL,
        TEST_GREATEREQUAL,
        TEST_NEVER,
        TEST_MAX_MODES,
    };

    virtual ~NiAlphaProperty();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void SetField(unsigned short, unsigned short, unsigned short);
    void SetBit(bool, unsigned short);
    void SetAlphaBlending(bool);
    bool GetAlphaBlending() const;
    void SetSrcBlendMode(int);
    int GetSrcBlendMode() const;
    void SetDestBlendMode(int);
    int GetDestBlendMode() const;
    void SetAlphaTesting(bool);
    bool GetAlphaTesting() const;
    void SetTestMode(int);
    int GetTestMode() const;
    void SetTestRef(unsigned char);
    void SetNoSorter(bool);
    bool GetNoSorter() const;
    virtual int Type() const;

    NiTFlags<unsigned short,NiProperty> m_uFlags;   // 0x28
    unsigned char m_ucAlphaTestRef;   // 0x2a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiAlphaProperty *, NiCloningProcess &);
    static NiObject *CreateObject();
    void SetUnique();
    void SetEnableEditorAlphaRef(bool);
    bool GetEnableEditorAlphaRef() const;
    static NiAlphaProperty *GetDefault();
};   // 0x30
