#include "f4_common.h"
#include <iosfwd>

namespace std {

class locale;

// Stream interface exposed by the runtime library.
class __declspec(dllimport) ios_base
{
public:
    typedef int fmtflags;
    typedef int iostate;
    static const fmtflags left = 0x40;
    static const fmtflags adjustfield = 0x1c0;
    static const iostate goodbit = 0;
    static const iostate badbit = 4;

    virtual ~ios_base();
    streamsize width() const;
    streamsize width(streamsize value);
    fmtflags flags() const;
    bool good() const;

    size_t _Stdstr;

private:
    struct _Iosarray;
    struct _Fnarray;
    iostate _Mystate;
    iostate _Except;
    fmtflags _Fmtfl;
    streamsize _Prec;
    streamsize _Wide;
    _Iosarray* _Arr;
    _Fnarray* _Calls;
    locale* _Ploc;
};

template<class Elem, class Traits>
class basic_streambuf
{
public:
    virtual ~basic_streambuf();
    virtual void _Lock();
    virtual void _Unlock();
    __declspec(dllimport) typename Traits::int_type sputc(Elem value);
    __declspec(dllimport) streamsize sputn(const Elem* text, streamsize count);
};

template<class Elem, class Traits>
class basic_ios : public ios_base
{
public:
    virtual void _Add_vtordisp1();
    virtual void _Add_vtordisp2();
    __declspec(dllimport) basic_streambuf<Elem, Traits>* rdbuf() const;
    __declspec(dllimport) basic_ostream<Elem, Traits>* tie() const;
    __declspec(dllimport) void setstate(iostate state, bool reraise = false);
    Elem fill() const { return _Fillch; }

private:
    basic_streambuf<Elem, Traits>* _Mystrbuf;
    basic_ostream<Elem, Traits>* _Tiestr;
    Elem _Fillch;
};

template<class Elem, class Traits>
class basic_ostream : virtual public basic_ios<Elem, Traits>
{
public:
    virtual ~basic_ostream();
    virtual void _Add_vtordisp2();
    __declspec(dllimport) basic_ostream& flush();
    __declspec(dllimport) void _Osfx();

    class sentry
    {
    public:
        explicit sentry(basic_ostream& stream) : stream(stream)
        {
            if (stream.rdbuf() != 0)
                stream.rdbuf()->_Lock();
            if (stream.good() && stream.tie() != 0)
                stream.tie()->flush();
            ready = stream.good();
        }

        ~sentry()
        {
            stream._Osfx();
            if (stream.rdbuf() != 0)
                stream.rdbuf()->_Unlock();
        }

        operator bool() const { return ready; }

    private:
        basic_ostream& stream;
        bool ready;
    };
};

// src: PC_PDB_2019 0x140260200
template<class Traits>
basic_ostream<char, Traits>& operator<<(basic_ostream<char, Traits>& stream, const char* text)
{
    ios_base::iostate state = ios_base::goodbit;
    const streamsize count = static_cast<streamsize>(Traits::length(text));
    streamsize padding = stream.width() <= 0 || stream.width() <= count
        ? 0 : stream.width() - count;
    const typename basic_ostream<char, Traits>::sentry sentry(stream);

    if (!sentry)
        state |= ios_base::badbit;
    else
    {
        if ((stream.flags() & ios_base::adjustfield) != ios_base::left)
            for (; padding > 0; --padding)
                if (Traits::eq_int_type(Traits::eof(), stream.rdbuf()->sputc(stream.fill())))
                {
                    state |= ios_base::badbit;
                    break;
                }

        if (state == ios_base::goodbit && stream.rdbuf()->sputn(text, count) != count)
            state |= ios_base::badbit;

        if (state == ios_base::goodbit)
            for (; padding > 0; --padding)
                if (Traits::eq_int_type(Traits::eof(), stream.rdbuf()->sputc(stream.fill())))
                {
                    state |= ios_base::badbit;
                    break;
                }
        stream.width(0);
    }

    stream.setstate(state);
    return stream;
}

template ostream& operator<< <char_traits<char> >(ostream&, const char*);

}
