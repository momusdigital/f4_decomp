#include "MemoryManager.h"

inline void operator delete(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

#include <streambuf>
namespace std {
template<> __declspec(dllimport) char* basic_streambuf<char,char_traits<char> >::gptr() const;
template<> __declspec(dllimport) char* basic_streambuf<char,char_traits<char> >::egptr() const;
template<> __declspec(dllimport) char* basic_streambuf<char,char_traits<char> >::_Gninc();
template<> __declspec(dllimport) char* basic_streambuf<char,char_traits<char> >::eback() const;
template<> __declspec(dllimport) void basic_streambuf<char,char_traits<char> >::setg(char*,char*,char*);
}
#include <fstream>

// src: PC_PDB_2019 0x140263730
template int std::basic_filebuf<char, std::char_traits<char> >::uflow();
