#include "f4_common.h"

extern "C" void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* Alloc(size_t size, void* info) = 0;
    virtual void unk58() = 0;
    virtual void Free(void* ptr) = 0;
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<T>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr<T>& operator=(const Ptr<T>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

namespace UTF8Util
{
size_t DecodeString(wchar_t* pbuffer, const char* putf8str, __int64 bytesLen = -1);
} // namespace UTF8Util

namespace Render
{
namespace Text
{
class TextFormat
{
public:
    uint8_t pad00[0x08];
    mutable uint32_t RefCount;

    ~TextFormat();

    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
        {
            this->~TextFormat();
            reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(const_cast<TextFormat*>(this));
        }
    }
};

class ParagraphFormat
{
public:
    uint8_t pad00[0x08];
    mutable uint32_t RefCount;

    ~ParagraphFormat();

    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
        {
            this->~ParagraphFormat();
            reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(const_cast<ParagraphFormat*>(this));
        }
    }
};

class StyledText
{
public:
    uint8_t pad00[0x30];
    const ParagraphFormat* pDefaultParagraphFormat;
    const TextFormat* pDefaultTextFormat;

    size_t GetLength() const;
    bool GetTextAndParagraphFormat(const TextFormat** ppTextFmt, const ParagraphFormat** ppParaFmt, size_t startPos);
    const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }
    const ParagraphFormat* GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }
};

class DocView
{
public:
    uint8_t pad00[0x10];
    StyledText* pDocument;
    uint8_t pad18[0xC0];
    void* pEditorKit;

    void SetParagraphFormat(const ParagraphFormat& fmt, size_t startPos = 0, size_t endPos = static_cast<size_t>(-1));
    void SetTextFormat(const TextFormat& fmt, size_t startPos = 0, size_t endPos = static_cast<size_t>(-1));
    StyledText* GetStyledText() const { return pDocument; }
    void* GetEditorKit() const { return pEditorKit; }
};
} // namespace Text
} // namespace Render

namespace GFx
{
namespace Text
{
class EditorKit
{
public:
    size_t GetCursorPos() const;
    void SetCursorPos(size_t pos, bool selectionAllowed = true);
};
} // namespace Text

class ASConstString
{
public:
    struct Node
    {
        const char* pData;
    };
    Node* pNode;

    unsigned GetLength() const;
    const char* ToCStr() const { return pNode->pData; }
};

class ASString : public ASConstString
{
};

class TextField
{
public:
    uint8_t pad00[0xE0];
    Render::Text::DocView* pDocument;

    bool HasStyleSheet() const;
    void ReplaceTextA(const wchar_t* ptext, size_t beginPos, size_t endPos, size_t textLen = static_cast<size_t>(-1));
    void SetDirtyFlag();
    Render::Text::DocView* GetDocView() const { return pDocument; }
};

namespace AS3
{
class Value
{
};

namespace Instances
{
namespace fl_text
{
class TextField
{
public:
    uint8_t pad00[0x60];
    GFx::TextField* pDispObj;

    // src: PC_PDB_2019 0x1423b7750
    GFx::TextField* GetTextField() const { return pDispObj; }
    void replaceText(const Value& result, long beginIndex, long endIndex, const ASString& newText);
};
} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_text::TextField::replaceText(const Value& result, long beginIndex, long endIndex, const ASString& newText)
{
        (void)result;
        GFx::TextField* ptf = GetTextField();
        if (ptf->HasStyleSheet())
            return;

        unsigned newTextLen = newText.GetLength();
        if (beginIndex < 0 || endIndex < 0 || static_cast<unsigned>(beginIndex) > static_cast<unsigned>(endIndex))
            return;

        unsigned uBegin = static_cast<unsigned>(beginIndex);
        unsigned uEnd = static_cast<unsigned>(endIndex);
        size_t len = ptf->GetDocView()->GetStyledText()->GetLength();
        size_t newLen = static_cast<size_t>(newTextLen) - (uEnd - uBegin) + len;

        Ptr<const Render::Text::TextFormat> ptfmt;
        Ptr<const Render::Text::ParagraphFormat> ppfmt;
        if (uBegin >= len)
        {
            ptfmt = ptf->GetDocView()->GetStyledText()->GetDefaultTextFormat();
            ppfmt = ptf->GetDocView()->GetStyledText()->GetDefaultParagraphFormat();
        }
        else
        {
            const Render::Text::TextFormat* _ptextFmt;
            const Render::Text::ParagraphFormat* _pparaFmt;
            ptf->GetDocView()->GetStyledText()->GetTextAndParagraphFormat(&_ptextFmt, &_pparaFmt, uBegin);
            ptfmt = _ptextFmt;
            ppfmt = _pparaFmt;
        }

        if (newTextLen < 1024)
        {
            wchar_t buf[1024];
            UTF8Util::DecodeString(buf, newText.ToCStr(), -1);
            ptf->ReplaceTextA(buf, uBegin, uEnd, static_cast<size_t>(-1));
        }
        else
        {
            wchar_t* pbuf = static_cast<wchar_t*>(reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Alloc((newTextLen + 1) * sizeof(wchar_t), 0));
            UTF8Util::DecodeString(pbuf, newText.ToCStr(), -1);
            ptf->ReplaceTextA(pbuf, uBegin, uEnd, static_cast<size_t>(-1));
            reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(pbuf);
        }

        if (ptf->GetDocView()->GetEditorKit() &&
            reinterpret_cast<GFx::Text::EditorKit*>(ptf->GetDocView()->GetEditorKit())->GetCursorPos() > newLen)
        {
            reinterpret_cast<GFx::Text::EditorKit*>(ptf->GetDocView()->GetEditorKit())->SetCursorPos(newLen, false);
        }

        if (ppfmt)
            ptf->GetDocView()->SetParagraphFormat(*ppfmt, uBegin, uBegin + newTextLen);
        if (ptfmt)
            ptf->GetDocView()->SetTextFormat(*ptfmt, uBegin, uBegin + newTextLen);

        ptf->SetDirtyFlag();
    }
