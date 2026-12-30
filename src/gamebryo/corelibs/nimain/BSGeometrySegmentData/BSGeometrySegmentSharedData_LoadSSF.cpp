#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}


namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    template <class T> struct char_traits {};

    template <class T>
    class allocator
    {
    public:
        void deallocate(T* ptr, size_t) { ::operator delete(ptr); }
        void destroy(T* ptr) { ptr->~T(); }
    };

    template <class Elem, class Traits = char_traits<Elem>, class Alloc = allocator<Elem> >
    class basic_string : public _Container_base0
    {
    public:
        union _Bxty { Elem _Buf[16 / sizeof(Elem)]; Elem* _Ptr; } _Bx;
        size_t _Mysize;
        size_t _Myres;

        const Elem* c_str() const { return (_Myres >= 16) ? _Bx._Ptr : _Bx._Buf; }

        void _Tidy(bool built = false)
        {
            if (built && _Myres >= 16)
            {
                Alloc al;
                al.deallocate(_Bx._Ptr, _Myres + 1);
            }
            _Myres = 15;
            _Mysize = 0;
            _Bx._Buf[0] = 0;
        }

        ~basic_string() { _Tidy(true); }
    };

    typedef basic_string<char, char_traits<char>, allocator<char> > string;

    template <class T>
    class _Vector_val : public _Container_base0
    {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };

    template <class T, class Alloc>
    class _Vector_alloc : public _Vector_val<T>
    {
    public:
        Alloc _Getal() const { return Alloc(); }
    };

    template <class T, class Alloc = allocator<T> >
    class vector : public _Vector_alloc<T, Alloc>
    {
    public:
        struct iterator { T* _Ptr; iterator(T* p) : _Ptr(p) {} T& operator*() const { return *_Ptr; } T* operator->() const { return _Ptr; } iterator& operator++() { ++_Ptr; return *this; } bool operator!=(const iterator& o) const { return _Ptr != o._Ptr; } };
        typedef iterator const_iterator;

        iterator begin() { return this->_Myfirst; }
        iterator end() { return this->_Mylast; }
        const_iterator begin() const { return this->_Myfirst; }
        const_iterator end() const { return this->_Mylast; }

        void _Destroy(T* first, T* last)
        {
            Alloc al = this->_Getal();
            for (; first != last; ++first)
                al.destroy(first);
        }

        void _Tidy()
        {
            if (this->_Myfirst != 0)
            {
                this->_Orphan_all();
                _Destroy(this->_Myfirst, this->_Mylast);
                this->_Getal().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
                this->_Myfirst = 0;
                this->_Mylast = 0;
                this->_Myend = 0;
            }
        }

        ~vector() { _Tidy(); }
    };
}


namespace Json
{
    enum ValueType { nullValue = 0 };

    class Value
    {
    public:
        typedef std::vector<std::string> Members;

        Value(ValueType type = nullValue);
        ~Value();
        Members getMemberNames() const;
        Value& operator[](const char* key);

    private:
        union ValueHolder
        {
            int64_t int_;
            double real_;
            char* string_;
        } value_;
        unsigned char type_;
        bool allocated_;
        struct CommentInfo;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

namespace BSGraphics
{
    namespace Utility
    {
        bool LoadSSFMetadata(const char* fileName, Json::Value& root);
    }
}

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    unsigned int QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    BSStringPool::Entry* pData;
};

class BSGeometrySegmentFlagData
{
public:
    void ReadFromJson(const Json::Value&);
};


class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted
{
public:
    void LoadSSF(const BSFixedString& arSSFValueName, const char* apFileName);

private:
    struct PerSegmentSharedData;
    BSFixedString SSFFileName;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int* pSegmentStarts;
    PerSegmentSharedData* pPerSegmentSharedData;
    BSGeometrySegmentFlagData SegmentsEnabledData;
};

// src: PC_PDB_2019 0x141b9b9d0
void BSGeometrySegmentSharedData::LoadSSF(const BSFixedString& arSSFValueName, const char* apFileName)
{
    if (SSFFileName.QLength() == 0)
        return;

    Json::Value root;
    BSGraphics::Utility::LoadSSFMetadata(SSFFileName.QString(), root);

    Json::Value::Members members = root.getMemberNames();
    for (const auto& name : members)
    {
        const char* key = name.c_str();
        const Json::Value& segment = root[key];
        BSFixedString geomName(key);
        if (geomName == arSSFValueName)
        {
            SegmentsEnabledData.ReadFromJson(segment);
            break;
        }
    }

}
