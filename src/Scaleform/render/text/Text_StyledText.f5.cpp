// Functions of Scaleform/render/text/Text_StyledText in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14227df50  Scaleform/render/text/Text_StyledText.cpp:1852
// src: PC_PDB_2019 0x14227df50 (function name)
// src: PDB 1.10.155 (class, member, method, enum, parameter and local names, layouts)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (base); objects of these classes go back to the global heap
    template <int Stat>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (member, assignment): takes the new object's reference before it lets go of the old one
    template <class C>
    class Ptr
    {
    public:
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    // src: PDB 1.10.155 (member, GetLength)
    class String
    {
    public:
        size_t GetLength() const;

        void* pData;
    };

    // src: PDB 1.10.155 (base, member)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        SizePolicy Policy;
    };

    // src: PDB 1.10.155 (Data, GetSize, operator[], Begin, Last, the Iterator with its members and operators)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataType::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        ValueType& operator[](size_t index) { return Data.Data[index]; }
        const ValueType& operator[](size_t index) const { return Data.Data[index]; }

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(ArrayBase* array, __int64 index = 0) : pArray(array), CurIndex(index) {}

            // steps on, but never past the end
            Iterator& operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (__int64)pArray->GetSize())
                        ++CurIndex;
                }
                return *this;
            }

            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            ValueType& operator*() const { return (*pArray)[CurIndex]; }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            ArrayBase* pArray;
            __int64 CurIndex;
        };

        Iterator Begin() { return Iterator(this); }
        Iterator Last() { return Iterator(this, (__int64)GetSize() - 1); }

        ArrayDataType Data;
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    template <class T>
    class RangeData
    {
    };

    // src: PDB 1.10.155 (RemoveRange, ExpandRange); the shared symbol map names both
    template <class T, class Array>
    class RangeDataArray
    {
    public:
        void RemoveRange(__int64 index, size_t length);
        void ExpandRange(__int64 index, size_t length);

        Array Ranges;
    };

    // src: PDB 1.10.155 (LowerBound, LowerBoundSliced)
    namespace Alg
    {
        template <class T>
        inline T PMin(const T first, const T second)
        {
            return (first < second) ? first : second;
        }

        // the first index in [start, end) whose item is not less than the value, by halving
        template <class Array, class Value, class Less>
        size_t LowerBoundSliced(const Array& arr, size_t start, size_t end, const Value& val, Less less)
        {
            __int64 lowest = (__int64)start;
            __int64 count = (__int64)(end - start);
            while (count > 0)
            {
                __int64 halfCount = count >> 1;
                __int64 probe = lowest + halfCount;
                if (less(arr[probe], val))
                {
                    lowest = probe + 1;
                    count = count - halfCount - 1;
                }
                else
                {
                    count = halfCount;
                }
            }
            return (size_t)lowest;
        }

        template <class Array, class Value, class Less>
        size_t LowerBound(const Array& arr, const Value& val, Less less)
        {
            return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
        }
    }

namespace Render
{
namespace Text
{
    class Allocator;

    // src: PDB 1.10.155 (base, members, IsUrlSet); a private stand-in
    class TextFormat : public NewOverrideBase<74>
    {
    public:
        // the URL counts only when it is marked present (bit 8 of the mask) and not empty
        bool IsUrlSet() const { return (PresentMask & 0x100) != 0 && Url.GetLength() != 0; }

        uint8_t unknown000[0x20];
        StringDH Url;
        uint8_t unknown030[0x1a];
        unsigned short PresentMask;
    };

    // src: PDB 1.10.155 (base, members, destructor, AddRef, Release); a private stand-in
    class ParagraphFormat : public NewOverrideBase<74>
    {
    public:
        ~ParagraphFormat();

        void AddRef() const { ++RefCount; }
        void Release() const
        {
            if (--RefCount == 0)
                delete this;
        }

        Allocator* pAllocator;
        mutable unsigned int RefCount;
        uint8_t unknown010[0x18];
    };

    // src: PDB 1.10.155 (base, members, the methods named below)
    class Paragraph : public NewOverrideBase<74>
    {
    public:
        // src: PDB 1.10.155 (members, GetSize, GetCharPtrAt, Remove, StrLen)
        class TextBuffer
        {
        public:
            size_t GetSize() const { return Size; }

            // the character at pos, or null outside the buffer
            const wchar_t* GetCharPtrAt(size_t at) const { return (pText && at < Size) ? pText + at : 0; }

            // cuts length characters at pos; a cut reaching the end only shortens the text
            void Remove(size_t pos, size_t length)
            {
                if (pos < Size)
                {
                    if (pos + length >= Size)
                    {
                        Size = pos;
                    }
                    else
                    {
                        memmove(pText + pos, pText + pos + length, (Size - (pos + length)) * sizeof(wchar_t));
                        Size -= length;
                    }
                }
            }

            static size_t StrLen(const wchar_t* text)
            {
                size_t count = 0;
                while (text[count] != 0)
                    ++count;
                return count;
            }

            wchar_t* pText;
            size_t Size;
            size_t Allocated;
        };

        size_t GetStartIndex() const { return StartIndex; }
        void SetStartIndex(size_t index) { StartIndex = index; }
        size_t GetSize() const { return Text.GetSize(); }
        wchar_t* GetText() { return Text.pText; }
        const ParagraphFormat* GetFormat() const { return pFormat.pObject; }

        // a paragraph may end in a null character, which its length does not count
        bool HasTermNull() const
        {
            size_t size = Text.GetSize();
            return (size > 0 && *Text.GetCharPtrAt(size - 1) == '\0');
        }

        bool HasNewLine() const
        {
            size_t size = Text.GetSize();
            if (size > 0)
            {
                wchar_t last = *Text.GetCharPtrAt(size - 1);
                return (last == '\r' || last == '\n');
            }
            return false;
        }

        size_t GetLength() const
        {
            size_t length = GetSize();
            if (length > 0 && HasTermNull())
                --length;
            return length;
        }

        bool IsEmpty() const { return GetLength() == 0; }

        void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
        void SetFormat(const ParagraphFormat* pfmt)
        {
            pFormat = const_cast<ParagraphFormat*>(pfmt);
            ++ModCounter;
        }

        void InsertString(Allocator* pallocator, const wchar_t* pstr, size_t pos, size_t length,
                          const TextFormat* pnewFmt);
        void Copy(Allocator* pallocator, const Paragraph& psrcPara, size_t startSrcIndex, size_t startDestIndex,
                  size_t length);
        void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);

        // the terminating null keeps a format of its own, one past the text's last run
        void SetTermNullFormat()
        {
            if (HasTermNull())
            {
                size_t length = GetLength();
                FormatInfo.ExpandRange(length, 1);
                FormatInfo.RemoveRange(length + 1, 1);
            }
        }

        // removes the characters from startPos up to endPos (all of them for the largest value), with their formats
        void Remove(size_t startPos, size_t endPos)
        {
            size_t length = (endPos == (size_t)-1) ? (size_t)-1 : (size_t)(endPos - startPos);
            if (length > 0)
            {
                Text.Remove(startPos, length);
                FormatInfo.RemoveRange(startPos, length);
                SetTermNullFormat();
                ++ModCounter;
            }
        }

        // cuts count characters off the end
        void Shrink(size_t count)
        {
            size_t size = Text.GetSize();
            count = Alg::PMin(count, size);
            Remove(size - count, size);
        }

        TextBuffer Text;
        Ptr<ParagraphFormat> pFormat;
        RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
        size_t StartIndex;
        unsigned long UniqueId;
        unsigned short ModCounter;
    };

    // src: PDB 1.10.155 (member, conversion)
    class StyledText
    {
    public:
        // src: PDB 1.10.155 (member, conversion)
        class ParagraphPtrWrapper
        {
        public:
            operator Paragraph*() { return pPara; }
            operator const Paragraph*() const { return pPara; }

            Paragraph* pPara;
        };

        typedef ArrayLH<ParagraphPtrWrapper, 2, ArrayDefaultPolicy> ParagraphArray;

        // src: PDB 1.10.155 (Compare, Less): a paragraph is less than an index that lies past its text
        struct ParagraphComparator
        {
            static int Compare(const Paragraph* paragraph, size_t index)
            {
                size_t start = paragraph->GetStartIndex();
                if (index >= start && index < (start + paragraph->GetSize()))
                    return 0;
                return (int)(start - index);
            }
            static int Less(const Paragraph* paragraph, size_t index) { return Compare(paragraph, index) < 0; }
        };

        enum NewLinePolicy
        {
            NLP_CompressCRLF = 0,
            NLP_ReplaceCRLF = 1,
            NLP_IgnoreCRLF = 2
        };

        // MSVC lays same-named virtual overloads out in reverse order: the char overload is slot 1, the wchar_t one
        // slot 2, as the PDB's vtable shows
        virtual ~StyledText();
        virtual void OnTextInserting(size_t startPos, size_t length, const wchar_t* ptxt);
        virtual void OnTextInserting(size_t startPos, size_t length, const char* ptxt);

        size_t GetLength() const;
        size_t InsertString(const wchar_t* pstr, size_t pos, size_t length, NewLinePolicy newLinePolicy,
                            const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);

        // bit 1 of the flags: '\r' is the internal new-line character
        bool IsNewLine0D() const { return (RTFlags & 2) != 0; }
        unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
        // bit 0: the text may hold a URL
        void SetMayHaveUrl() { RTFlags |= 1; }

        ParagraphArray::Iterator GetParagraphIterator() { return Paragraphs.Begin(); }

        // the paragraph holding index, else the last one; the index within it goes to pindexInParagraph
        ParagraphArray::Iterator GetNearestParagraphByIndex(size_t index, size_t* pindexInParagraph)
        {
            if (Paragraphs.GetSize() > 0)
            {
                size_t found = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                if (found == Paragraphs.GetSize())
                    --found;
                ParagraphArray::Iterator nearest(Paragraphs.Begin() + (int)found);
                if (pindexInParagraph)
                    *pindexInParagraph = index - ((Paragraph*)*nearest)->GetStartIndex();
                return nearest;
            }
            return ParagraphArray::Iterator();
        }

        Paragraph* GetLastParagraph()
        {
            ParagraphArray::Iterator last = Paragraphs.Last();
            if (!last.IsFinished())
                return *last;
            return 0;
        }

    protected:
        Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt);
        Paragraph* InsertNewParagraph(ParagraphArray::Iterator& iter, const ParagraphFormat* pdefParaFmt);

        // the text ends in a new line or a terminating null
        void EnsureTermNull()
        {
            Paragraph* last = GetLastParagraph();
            if (!last)
                last = AppendNewParagraph(0);
            if (last && !last->HasNewLine())
                last->AppendTermNull(pTextAllocator.pObject, pDefaultTextFormat.pObject);
        }

    public:
        uint8_t unknown008[0x8];
        Ptr<Allocator> pTextAllocator;
        ParagraphArray Paragraphs;
        Ptr<ParagraphFormat> pDefaultParagraphFormat;
        Ptr<TextFormat> pDefaultTextFormat;
        unsigned char RTFlags;
    };

    // Inserts length characters of pstr (up to its null for the largest length) at pos. Each line goes into a
    // paragraph of its own: a new-line character splits the paragraph it falls in, the part after it moving into a
    // new paragraph; the policy says whether CR LF counts as one new line, each as its own, or neither. Returns the
    // number of characters inserted.
    size_t StyledText::InsertString(const wchar_t* pstr, size_t pos, size_t length, NewLinePolicy newLinePolicy,
                                    const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt)
    {
        if (length == 0)
            return 0;
        if (pos > GetLength())
            pos = GetLength();

        if (length == (size_t)-1)
            length = Paragraph::TextBuffer::StrLen(pstr);

        OnTextInserting(pos, length, pstr);

        size_t indexInParagraph = 0;
        size_t remaining = length;
        __int64 newLineIndex;
        ParagraphArray::Iterator paraIter = GetNearestParagraphByIndex(pos, &indexInParagraph);

        size_t lineLength;
        size_t nextStart = (!paraIter.IsFinished()) ? ((Paragraph*)*paraIter)->GetStartIndex() : 0;
        wchar_t character = 0;
        size_t inserted = 0;

        do
        {
            if (newLinePolicy == NLP_IgnoreCRLF)
            {
                // drop the new-line characters in front
                while (remaining > 0 && (*pstr == '\r' || *pstr == '\n'))
                {
                    ++pstr;
                    --remaining;
                }
                if (remaining == 0)
                    break;
            }
            if (paraIter.IsFinished())
            {
                // no paragraph left: start a new one
                AppendNewParagraph(pdefParaFmt);
                paraIter = GetParagraphIterator();
                indexInParagraph = 0;
            }
            Paragraph* paragraph = *paraIter;
            if (paragraph->IsEmpty())
                paragraph->SetFormat(pTextAllocator.pObject, *pdefParaFmt);

            lineLength = 0;
            newLineIndex = -1;
            // after a CR, the LF of a CR LF pair is the same new line
            if (newLinePolicy == NLP_CompressCRLF && character == '\r' && pstr[lineLength] == '\n')
            {
                ++pstr;
                --remaining;
                if (remaining == 0)
                    break;
            }
            // the line ends at a new-line character or a null
            for (; lineLength < remaining; ++lineLength)
            {
                character = pstr[lineLength];
                if (character == '\n' || character == '\r')
                {
                    if (newLinePolicy != NLP_IgnoreCRLF)
                        newLineIndex = lineLength;
                    else
                        character = 1;
                    break;
                }
                else if (character == '\0')
                {
                    break;
                }
            }
            if (character == '\n' || character == '\r')
                ++lineLength;

            if (newLineIndex != -1)
            {
                // split: the rest of this paragraph moves into a new one after it, with the same format
                ParagraphArray::Iterator newParaIter = paraIter;
                ++newParaIter;
                Paragraph& newParagraph = *InsertNewParagraph(newParaIter, pdefParaFmt);
                newParagraph.SetFormat(paragraph->GetFormat());
                newParagraph.Copy(pTextAllocator.pObject, *paragraph, indexInParagraph, 0,
                                  paragraph->GetSize() - indexInParagraph);

                size_t tailLength = paragraph->GetSize();
                tailLength -= indexInParagraph;

                paragraph->InsertString(pTextAllocator.pObject, pstr, indexInParagraph, lineLength, pdefTextFmt);

                if (tailLength > 0)
                    paragraph->Shrink(tailLength);
            }
            else
            {
                paragraph->InsertString(pTextAllocator.pObject, pstr, indexInParagraph, lineLength, pdefTextFmt);
            }
            // the line's new-line character becomes the text's own
            if ((character == '\r' || character == '\n') && character != NewLineChar())
            {
                wchar_t* text = paragraph->GetText();
                text[indexInParagraph + lineLength - 1] = NewLineChar();
            }

            remaining -= lineLength;
            pstr += lineLength;
            inserted += lineLength;
            paragraph->SetStartIndex(nextStart);

            // with new lines ignored, the text stays in the same paragraph
            if (newLinePolicy != NLP_IgnoreCRLF)
            {
                indexInParagraph = 0;
                nextStart += paragraph->GetSize();
                ++paraIter;
            }
            else
            {
                indexInParagraph += lineLength;
            }
        } while (remaining > 0 && character != '\0');

        // the paragraphs after the insertion start further on
        for (; !paraIter.IsFinished(); ++paraIter)
        {
            Paragraph* paragraph = *paraIter;
            paragraph->SetStartIndex(nextStart);
            nextStart += paragraph->GetSize();
        }

        EnsureTermNull();

        if (pdefTextFmt->IsUrlSet())
            SetMayHaveUrl();
        return inserted;
    }
}
}
}
