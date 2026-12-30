#include "f4_common.h"
#include <stdio.h>
#include <xstring>

extern unsigned char MemoryManager_Instance_cbuffer[];	// the memory manager's instance data
extern unsigned MemoryManager_Instance_uiinitFence;	// its initialisation state

void MemoryManager_UpdateInitState(unsigned char *_Manager, unsigned *_State);	// MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char *_Manager, void *_Ptr, bool _Aligned);	// MemoryManager::Deallocate

// The game's global delete: it hands the block back to the memory manager.
void __CRTDECL operator delete(void *_Ptr) throw()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, false);
}

// The stream buffer base, the codecvt facet and the file buffer, declared the way the
// Standard library declares them: the char instantiations live in the C++ library DLL,
// so their members are imported calls rather than inlined pointer reads.
// src: PC_PDB_2019 0x140263010
namespace std {

class locale;

template<class _Elem, class _Traits>
class basic_streambuf;

template<>
class __declspec(dllimport) basic_streambuf<char, char_traits<char> >
{	// stream buffer of char elements, instantiated by the C++ library DLL
public:
	virtual ~basic_streambuf();

protected:
	char *eback() const;
	char *pptr() const;
	void setg(char *_First, char *_Next, char *_Last);
	char *epptr() const;
	char *_Pninc();

private:
	char *_Gfirst;	// beginning of read buffer
	char *_Pfirst;	// beginning of write buffer
	char **_IGfirst;	// pointer to beginning of read buffer
	char **_IPfirst;	// pointer to beginning of write buffer
	char *_Gnext;	// current position in read buffer
	char *_Pnext;	// current position in write buffer
	char **_IGnext;	// pointer to current position in read buffer
	char **_IPnext;	// pointer to current position in write buffer

	int _Gcount;	// length of read buffer
	int _Pcount;	// length of write buffer
	int *_IGcount;	// pointer to length of read buffer
	int *_IPcount;	// pointer to length of write buffer

protected:
	locale *_Plocale;	// pointer to imbued locale object
};

template<class _Elem, class _Byte, class _Statype>
class codecvt;

template<>
class __declspec(dllimport) codecvt<char, char, int>
{	// facet for converting between char and char, in the C++ library DLL
public:
	enum
		{	// constants for different parse states
		ok, partial, error, noconv};
	typedef int result;

	result out(int &_State,
		const char *_First1, const char *_Last1, const char *&_Mid1,
		char *_First2, char *_Last2, char *&_Mid2) const;
};

template<class _Elem, class _Traits>
class basic_filebuf;

template<>
class basic_filebuf<char, char_traits<char> >
	: public basic_streambuf<char, char_traits<char> >
{	// stream buffer associated with a C stream
public:
	typedef basic_streambuf<char, char_traits<char> > _Mysb;
	typedef char_traits<char>::int_type int_type;
	typedef codecvt<char, char, int> _Cvt;

protected:
	virtual int_type overflow(int_type _Meta = char_traits<char>::eof());

private:
	void _Reset_back()
		{	// restore buffer after putback
		if (_Mysb::eback() == &_Mychar)
			_Mysb::setg(_Set_eback, _Set_egptr, _Set_egptr);
		}

	char *_Set_eback;	// saves eback() during one-element putback
	char *_Set_egptr;	// saves egptr()

	const _Cvt *_Pcvt;	// pointer to codecvt facet (may be null)
	char _Mychar;	// putback character, when ungetc fails
	bool _Wrotesome;	// true if homing sequence may be needed
	int _State;	// current conversion state
	bool _Closef;	// true if C stream must be closed
	_iobuf *_Myfile;	// pointer to C stream
};

typedef char_traits<char> _Traits;

int basic_filebuf<char, char_traits<char> >::overflow(int _Meta)
	{	// put an element to stream
	if (_Traits::eq_int_type(_Traits::eof(), _Meta))
		return (_Traits::not_eof(_Meta));	// EOF, return success code
	else if (_Mysb::pptr() != 0 && _Mysb::pptr() < _Mysb::epptr())
		{	// room in buffer, store it
		*_Mysb::_Pninc() = _Traits::to_char_type(_Meta);
		return (_Meta);
		}
	else if (_Myfile == 0)
		return (_Traits::eof());	// no open C stream, fail
	_Reset_back();	// revert from _Mychar buffer
	if (_Pcvt == 0)
		return (fputc(_Traits::to_char_type(_Meta), _Myfile) != EOF
			? _Meta : _Traits::eof());	// no codecvt facet, put as is
	else
		{	// put using codecvt facet
		const int _STRING_INC = 8;
		const char _Ch = _Traits::to_char_type(_Meta);
		const char *_Src;
		char *_Dest;

		string _Str(_STRING_INC, '\0');
		for (; ; )
			switch (_Pcvt->out(_State,
				&_Ch, &_Ch + 1, _Src,
				&*_Str.begin(), &*_Str.begin() + _Str.size(), _Dest))
			{	// test result of converting one element
			case _Cvt::partial:
			case _Cvt::ok:
				{	// converted something, try to put it out
				size_t _Count = _Dest - &*_Str.begin();
				if (0 < _Count && _Count !=
					fwrite(&*_Str.begin(), 1, _Count, _Myfile))
					return (_Traits::eof());	// write failed

				_Wrotesome = true;	// write succeeded
				if (_Src != &_Ch)
					return (_Meta);	// converted whole element

				if (0 < _Count)
					;
				else if (_Str.size() < 4 * _STRING_INC)
					_Str.append(_STRING_INC, '\0');	// try with more space
				else
					return (_Traits::eof());	// conversion failed
				break;
				}

			case _Cvt::noconv:
				return (fputc(_Ch, _Myfile) != EOF ? _Meta
					: _Traits::eof());	// no conversion, put as is

			default:
				return (_Traits::eof());	// conversion failed
			}
		}
	}

}
