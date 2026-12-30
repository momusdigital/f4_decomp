#include "f4_common.h"

// src: PC_PDB_2019 0x142128750 (Scaleform::GFx::ResourceId::GenerateIdString, Scaleform/GFx/GFx_Resource.cpp)
// Writes the id as a type letter followed by its index in upper-case hex; returns the length of the hex part.

namespace Scaleform
{
typedef unsigned __int64 UPInt;

class StringDataPtr;
class FmtResource;

extern const void* const Scaleform_String_InitStruct_vftable[];   // String::InitStruct vtable

// src: Scaleform (String::InitStruct). Its vtable is not bound in the shared map, so the pointer is modelled as a
// field that the inline destructor resets, as the game's code does.
class String
{
public:
    class InitStruct
    {
    public:
        ~InitStruct() { vtable = Scaleform_String_InitStruct_vftable; }

        const void* const* vtable;   // 00
    };
};

// src: PC_PDB_2019 (Scaleform::Formatter)
class Formatter
{
public:
    virtual ~Formatter();
    virtual void SetParent(const FmtResource& res);
    virtual void Parse(const StringDataPtr& str);
    virtual void Convert() = 0;

    void* pParentFmt;           // 08
    bool IsConverted;           // 10
};

class LongFormatter;

void Scaleform_LongFormatter_InitString(const String::InitStruct* initStruct, char* pbuffer, UPInt size);   // LongFormatter::InitString
UPInt Scaleform_LongFormatter_GetSize(const LongFormatter* formatter);                                // LongFormatter::GetSizeInternal

// src: PC_PDB_2019 (Scaleform::LongFormatter); only the members used here
class LongFormatter : public Formatter, public String::InitStruct
{
public:
    LongFormatter(unsigned int v);

    virtual void Convert();

    LongFormatter& SetBigLetters(bool flag = true) { BigLetters = flag; return *this; }
    LongFormatter& SetBase(unsigned base) { Base = base; return *this; }

    unsigned int Flags20;           // 20
    unsigned char Flags24;          // 24
    unsigned char Flags25;          // 25
    bool BigLetters : 1;            // 26 bit 0
    char* pValueStr;                // 28
    unsigned int Base : 5;          // 30
    UPInt Value;                    // 38
    char Buff[29];                  // 40, filled from the end (5c)
};

namespace GFx
{
// src: PC_PDB_2019 (Scaleform::GFx::ResourceId)
class ResourceId
{
public:
    unsigned GenerateIdString(char* pbuffer, UPInt bufferSize, char suffixLetter) const;

    unsigned long Id;   // 00
};

unsigned ResourceId::GenerateIdString(char* pbuffer, UPInt bufferSize, char suffixLetter) const
{
    if (!suffixLetter)
    {
        switch (Id & 0xfff0000)
        {
        case 0x50000:
            *pbuffer++ = 'G';
            break;
        case 0x60000:
        case 0x90000:
            *pbuffer++ = 'F';
            break;
        default:
            *pbuffer++ = 'I';
            break;
        }
    }
    else
        *pbuffer++ = suffixLetter;

    LongFormatter f((unsigned short)Id);
    f.SetBigLetters().SetBase(16).Convert();
    Scaleform_LongFormatter_InitString(&f, pbuffer, bufferSize);
    return (unsigned)Scaleform_LongFormatter_GetSize(&f);
}
}
}
