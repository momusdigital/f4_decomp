#include "f4_common.h"
#include <vector>

// bnet's allocation hooks (function pointers set by the Bethesda.net library)
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

namespace bnet {
    namespace _impl {
        // src: PC_PDB_2019 (class name)
        template <class T>
        class StdAllocator {
        public:
            typedef T value_type;
            typedef T* pointer;
            typedef const T* const_pointer;
            typedef T& reference;
            typedef const T& const_reference;
            typedef size_t size_type;
            typedef ptrdiff_t difference_type;

            template <class U>
            struct rebind {
                typedef StdAllocator<U> other;
            };

            StdAllocator() {}
            template <class U>
            StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
            void deallocate(pointer apMemory, size_type) { bnet_impl_detail_ToValue_ctor_helper(apMemory); }
        };

        template <class T, class U>
        bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
        template <class T, class U>
        bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
    }
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > BnetCharVector;

typedef std::move_iterator<BnetCharVector::iterator> BnetCharMoveIter;

// src: PC_PDB_2019 0x1425899e0 (the VS2012 body; this unit called the imported _Container_base0::_Orphan_all)
template <>
template <>
void BnetCharVector::_Insert<BnetCharMoveIter>(const_iterator _Where, BnetCharMoveIter _First, BnetCharMoveIter _Last, std::forward_iterator_tag)
{
    size_type _Count = 0;
    std::_Distance(_First, _Last, _Count);

    if (_Count == 0)
        ;
    else if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            _Xlen();

        size_type _Capacity = _Grow_to(size() + _Count);
        pointer _Newvec = this->_Getal().allocate(_Capacity);
        pointer _Ptr = _Newvec;

        try {
            _Ptr = _Umove(this->_Myfirst, _Where._Ptr, _Newvec);
            _Ptr = _Ucopy(_First, _Last, _Ptr);
            _Umove(_Where._Ptr, this->_Mylast, _Ptr);
        } catch (...) {
            _Destroy(_Newvec, _Ptr);
            this->_Getal().deallocate(_Newvec, _Capacity);
            throw;
        }

        _Count += size();
        if (this->_Myfirst != pointer()) {
            _Destroy(this->_Myfirst, this->_Mylast);
            this->_Getal().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        }

        void (std::_Container_base0::*pfnOrphanAll)() = &std::_Container_base0::_Orphan_all;
        (this->*pfnOrphanAll)();
        this->_Myend = _Newvec + _Capacity;
        this->_Mylast = _Newvec + _Count;
        this->_Myfirst = _Newvec;
    } else {
        _Ucopy(_First, _Last, this->_Mylast);
        std::rotate(_Where._Ptr, this->_Mylast, this->_Mylast + _Count);
        this->_Mylast += _Count;
        _Orphan_range(_Where._Ptr, this->_Mylast);
    }
}
