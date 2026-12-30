#include "f4_common.h"
#include <string>
#include <memory>

// The game's allocator for its wide strings.  src: modding community (Buffout 4 PDB)
template <class T>
class myallocator : public std::allocator<T> {
public:
    template <class U>
    struct rebind {
        typedef myallocator<U> other;
    };
    myallocator() {}
    myallocator(const myallocator&) {}
    template <class U>
    myallocator(const myallocator<U>&) {}
};
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > GameWString;
// std::basic_string<wchar_t,...,myallocator<wchar_t>>::compare(basic_string&)  // src: modding community (Buffout 4 PDB)
template int GameWString::compare(const GameWString&) const;
