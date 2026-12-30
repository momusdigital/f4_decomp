#include "f4_common.h"

// src: PC_PDB_2019 0x142160750 (function name, parameter names arr, start, end and less, local names stack and Threshold)
// src: PDB 1.10.155 (class, struct, member, method names, layouts and template arguments of the stand-in types)

namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template, the allocator with the heap of the address)
    template <class Elem, int StatTag>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataBase
    {
        typedef Elem ElemType;

        Elem* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (struct template, base, member pHeap)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataDH : ArrayDataBase<Elem, Alloc, Growth>
    {
        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member Data, operator[])
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ElemType ElemType;

        ElemType& operator[](unsigned __int64 position) { return Data.Data[position]; }

    protected:
        Store Data;
    };

    // src: PDB 1.10.155 (class template, base: the array with its own heap; the statistics id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> >
    {
    };

    // src: PDB 1.10.155 (struct template, members First and Second)
    template <class FirstT, class SecondT>
    struct Pair
    {
        FirstT First;
        SecondT Second;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode, the constructors from a node and from another holder)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}
            ASStringNodeHolder(const ASStringNodeHolder& from) : pNode(from.pNode) {}

            ASStringNode* pNode;
        };

        class ASString;

        // src: PDB 1.10.155 (class, base, the constructors from a node, from a string and from another constant string,
        // GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
            explicit ASConstString(const ASString& from);
            ASConstString(const ASConstString& from) : ASStringNodeHolder(from) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor,
        // operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& from) : ASConstString(from) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& from) { AssignNode(from.pNode); }

            // the library forces this one inline
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (the constructor from a string); defined after the string class, as the library's header does
        inline ASConstString::ASConstString(const ASString& from) : ASStringNodeHolder(from.GetNode()) {}

        namespace AS3
        {
            class Value;

            namespace Impl
            {
                // src: PDB 1.10.155 (struct template, base, member Third)
                template <class FirstT, class SecondT, class ThirdT>
                struct Triple : public Pair<FirstT, SecondT>
                {
                    ThirdT Third;
                };

                // src: PDB 1.10.155 (class, members Desc, CaseInsensitive and UseLocale, the constructor, operator(),
                // operator=, Compare)
                class CompareAsString
                {
                public:
                    CompareAsString(bool descending, bool caseless, bool localeAware)
                        : Desc(descending), CaseInsensitive(caseless), UseLocale(localeAware)
                    {
                    }

                    bool operator()(const Triple<ASString, const Value*, unsigned long>& left,
                                    const Triple<ASString, const Value*, unsigned long>& right) const
                    {
                        return Compare(left.First, right.First) < 0;
                    }

                private:
                    CompareAsString& operator=(const CompareAsString&);

                    int Compare(const ASString&, const ASString&) const;

                    const bool Desc;
                    const bool CaseInsensitive;
                    const bool UseLocale;
                };
            }
        }
    }

    namespace Alg
    {
        // src: PC_PDB_2019 0x142161530 (function name; kept copy of the string-key triple's instance)
        // the library forces this one inline: exchanges two values through a copy
        template <class Item>
        __forceinline void Swap(Item& one, Item& other)
        {
            Item held(one);
            one = other;
            other = held;
        }

        template <class Seq, class Before>
        bool QuickSortSlicedSafe(Seq& arr, unsigned __int64 start, unsigned __int64 end, Before less);

        // src: PC_PDB_2019 0x142160750
        // the safe sliced quick sort for the string keys of Array's sort: an explicit stack of sub-ranges, insertion
        // sort below the threshold, false when the comparison runs off either end
        template <>
        bool QuickSortSlicedSafe<ArrayDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >,
                                 GFx::AS3::Impl::CompareAsString>(
            ArrayDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >& arr,
            unsigned __int64 start, unsigned __int64 end, GFx::AS3::Impl::CompareAsString less)
        {
            enum
            {
                Threshold = 9
            };

            if (end - start < 2) return true;

            __int64 stack[80];
            __int64* next = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 count = high - low;
                __int64 up, down, middle;

                if (count > Threshold)
                {
                    // pivot on the middle element, moved to the front
                    middle = low + count / 2;
                    Swap(arr[low], arr[middle]);

                    up = low + 1;
                    down = high - 1;

                    // sort the front, the next and the last element among themselves
                    if (less(arr[down], arr[up])) Swap(arr[down], arr[up]);
                    if (less(arr[low], arr[up])) Swap(arr[low], arr[up]);
                    if (less(arr[down], arr[low])) Swap(arr[down], arr[low]);

                    for (;;)
                    {
                        do
                        {
                            up++;
                            if (up >= high)
                                return false;
                        } while (less(arr[up], arr[low]));
                        do
                        {
                            down--;
                            if (down < 0)
                                return false;
                        } while (less(arr[low], arr[down]));

                        if (up > down)
                        {
                            break;
                        }

                        Swap(arr[up], arr[down]);
                    }

                    Swap(arr[low], arr[down]);

                    // keep the bigger side for later, go on with the smaller
                    if (down - low > high - up)
                    {
                        next[0] = low;
                        next[1] = down;
                        low = up;
                    }
                    else
                    {
                        next[0] = up;
                        next[1] = high;
                        high = down;
                    }
                    next += 2;
                }
                else
                {
                    // few elements left: sort them by insertion, then take the next saved range
                    down = low;
                    up = down + 1;

                    for (; up < high; down = up, up++)
                    {
                        for (; less(arr[down + 1], arr[down]); down--)
                        {
                            Swap(arr[down + 1], arr[down]);
                            if (down == low)
                            {
                                break;
                            }
                        }
                    }
                    if (next > stack)
                    {
                        next -= 2;
                        low = next[0];
                        high = next[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
            return true;
        }
    }
}
