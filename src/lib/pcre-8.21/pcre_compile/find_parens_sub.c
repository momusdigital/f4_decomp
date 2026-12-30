/* Target: find_parens_sub, 0x1423446e0.  // src: PCRE 8.21 pcre_compile.c (the function's name in the stock source)
   Stock PCRE 8.21 release text, cut to what find_parens_sub needs: the build defines (Scaleform GFx 4.3.28's PCRE
   config.h values), then the lines of pcre.h, pcre_internal.h, ucp.h and pcre_compile.c up to find_parens_sub that it uses
   (comments, unused declarations and other function bodies left out, backslash-continued lines joined: the
   site refuses them). Called functions are declared, "static" is left out where the function stands alone, and names the
   shared map lacks are given as FUN_/DAT_<address> as the site asks. Built as C with Visual C++ 2010.
   PCRE is Copyright (c) 1997-2011 University of Cambridge, written by Philip Hazel,
   BSD licence (see LICENCE in the PCRE distribution). */
#define SUPPORT_UTF8
#define PCRE_STATIC
#define LINK_SIZE 2
#define NEWLINE -2
#define BSR_ANYCRLF 1
#define MATCH_LIMIT 10000000
#define MATCH_LIMIT_RECURSION MATCH_LIMIT
#define MAX_NAME_SIZE 32
#define MAX_NAME_COUNT 10000
#define POSIX_MALLOC_THRESHOLD 10
#define _pcre_is_newline pcre_is_newline

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif
#define NLBLOCK cd
#define PSEND   end_pattern
#ifndef PCRE_INTERNAL_H
#define PCRE_INTERNAL_H
#if 0
#define PCRE_DEBUG
#endif
#if defined EBCDIC && defined SUPPORT_UTF8
#error The use of both EBCDIC and SUPPORT_UTF8 is not supported.
#endif
#if defined SUPPORT_UCP && !defined SUPPORT_UTF8
#define SUPPORT_UTF8 1
#endif
#undef DPRINTF
#ifdef PCRE_DEBUG
#define DPRINTF(p) printf p
#else
#define DPRINTF(p)
#endif
#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef PCRE_EXP_DECL
#  ifdef _WIN32
#    ifndef PCRE_STATIC
#      define PCRE_EXP_DECL       extern __declspec(dllexport)
#      define PCRE_EXP_DEFN       __declspec(dllexport)
#      define PCRE_EXP_DATA_DEFN  __declspec(dllexport)
#    else
#      define PCRE_EXP_DECL       extern
#      define PCRE_EXP_DEFN
#      define PCRE_EXP_DATA_DEFN
#    endif
#  else
#    ifdef __cplusplus
#      define PCRE_EXP_DECL       extern "C"
#    else
#      define PCRE_EXP_DECL       extern
#    endif
#    ifndef PCRE_EXP_DEFN
#      define PCRE_EXP_DEFN       PCRE_EXP_DECL
#    endif
#    ifndef PCRE_EXP_DATA_DEFN
#      define PCRE_EXP_DATA_DEFN
#    endif
#  endif
#endif
#ifndef PCRE_CALL_CONVENTION
#define PCRE_CALL_CONVENTION
#endif
#if USHRT_MAX == 65535
typedef unsigned short pcre_uint16;
#elif UINT_MAX == 65535
typedef unsigned int pcre_uint16;
#else
#error Cannot determine a type for 16-bit unsigned integers
#endif
#if UINT_MAX == 4294967295
typedef unsigned int pcre_uint32;
#elif ULONG_MAX == 4294967295
typedef unsigned long int pcre_uint32;
#else
#error Cannot determine a type for 32-bit unsigned integers
#endif
#if HAVE_STDINT_H
#include <stdint.h>
#elif HAVE_INTTYPES_H
#include <inttypes.h>
#endif
#if defined INT64_MAX || defined int64_t
#else
#endif
typedef unsigned char uschar;
#define NLTYPE_FIXED    0
#define IS_NEWLINE(p)    ((NLBLOCK->nltype != NLTYPE_FIXED)?      ((p) < NLBLOCK->PSEND &&       _pcre_is_newline((p), NLBLOCK->nltype, NLBLOCK->PSEND, &(NLBLOCK->nllen),        utf8))      :      ((p) <= NLBLOCK->PSEND - NLBLOCK->nllen &&       (p)[0] == NLBLOCK->nl[0] &&       (NLBLOCK->nllen == 1 || (p)[1] == NLBLOCK->nl[1])      )    )
#ifdef CUSTOM_SUBJECT_PTR
#define PCRE_SPTR CUSTOM_SUBJECT_PTR
#define USPTR CUSTOM_SUBJECT_PTR
#else
#define PCRE_SPTR const char *
#define USPTR const unsigned char *
#endif
#ifndef _PCRE_H
#define _PCRE_H
#if defined(_WIN32) && !defined(PCRE_STATIC)
#  ifndef PCRE_EXP_DECL
#    define PCRE_EXP_DECL  extern __declspec(dllimport)
#  endif
#  ifdef __cplusplus
#    ifndef PCRECPP_EXP_DECL
#      define PCRECPP_EXP_DECL  extern __declspec(dllimport)
#    endif
#    ifndef PCRECPP_EXP_DEFN
#      define PCRECPP_EXP_DEFN  __declspec(dllimport)
#    endif
#  endif
#endif
#ifndef PCRE_EXP_DECL
#  ifdef __cplusplus
#    define PCRE_EXP_DECL  extern "C"
#  else
#    define PCRE_EXP_DECL  extern
#  endif
#endif
#ifdef __cplusplus
#  ifndef PCRECPP_EXP_DECL
#    define PCRECPP_EXP_DECL  extern
#  endif
#  ifndef PCRECPP_EXP_DEFN
#    define PCRECPP_EXP_DEFN
#  endif
#endif
#include <stdlib.h>
#ifdef __cplusplus
extern "C" {
#endif

 

#define PCRE_CASELESS           0x00000001   
#define PCRE_MULTILINE          0x00000002   
#define PCRE_DOTALL             0x00000004   
#define PCRE_EXTENDED           0x00000008   
#define PCRE_ANCHORED           0x00000010   
#define PCRE_DOLLAR_ENDONLY     0x00000020   
#define PCRE_EXTRA              0x00000040   
#define PCRE_NOTBOL             0x00000080   
#define PCRE_NOTEOL             0x00000100   
#define PCRE_UNGREEDY           0x00000200   
#define PCRE_NOTEMPTY           0x00000400   
#define PCRE_UTF8               0x00000800   
#define PCRE_NO_AUTO_CAPTURE    0x00001000   
#define PCRE_NO_UTF8_CHECK      0x00002000   
#define PCRE_AUTO_CALLOUT       0x00004000   
#define PCRE_PARTIAL_SOFT       0x00008000   
#define PCRE_PARTIAL            0x00008000   
#define PCRE_DFA_SHORTEST       0x00010000   
#define PCRE_DFA_RESTART        0x00020000   
#define PCRE_FIRSTLINE          0x00040000   
#define PCRE_DUPNAMES           0x00080000   
#define PCRE_NEWLINE_CR         0x00100000   
#define PCRE_NEWLINE_LF         0x00200000   
#define PCRE_NEWLINE_CRLF       0x00300000   
#define PCRE_NEWLINE_ANY        0x00400000   
#define PCRE_NEWLINE_ANYCRLF    0x00500000   
#define PCRE_BSR_ANYCRLF        0x00800000   
#define PCRE_BSR_UNICODE        0x01000000   
#define PCRE_JAVASCRIPT_COMPAT  0x02000000   
#define PCRE_NO_START_OPTIMIZE  0x04000000   
#define PCRE_NO_START_OPTIMISE  0x04000000   
#define PCRE_PARTIAL_HARD       0x08000000   
#define PCRE_NOTEMPTY_ATSTART   0x10000000   
#define PCRE_UCP                0x20000000   

 

#define PCRE_ERROR_NOMATCH         (-1)
#define PCRE_ERROR_NULL            (-2)
#define PCRE_ERROR_BADOPTION       (-3)
#define PCRE_ERROR_BADMAGIC        (-4)
#define PCRE_ERROR_UNKNOWN_OPCODE  (-5)
#define PCRE_ERROR_UNKNOWN_NODE    (-5)   
#define PCRE_ERROR_NOMEMORY        (-6)
#define PCRE_ERROR_NOSUBSTRING     (-7)
#define PCRE_ERROR_MATCHLIMIT      (-8)
#define PCRE_ERROR_CALLOUT         (-9)   
#define PCRE_ERROR_BADUTF8        (-10)
#define PCRE_ERROR_BADUTF8_OFFSET (-11)
#define PCRE_ERROR_PARTIAL        (-12)
#define PCRE_ERROR_BADPARTIAL     (-13)
#define PCRE_ERROR_INTERNAL       (-14)
#define PCRE_ERROR_BADCOUNT       (-15)
#define PCRE_ERROR_DFA_UITEM      (-16)
#define PCRE_ERROR_DFA_UCOND      (-17)
#define PCRE_ERROR_DFA_UMLIMIT    (-18)
#define PCRE_ERROR_DFA_WSSIZE     (-19)
#define PCRE_ERROR_DFA_RECURSE    (-20)
#define PCRE_ERROR_RECURSIONLIMIT (-21)
#define PCRE_ERROR_NULLWSLIMIT    (-22)   
#define PCRE_ERROR_BADNEWLINE     (-23)
#define PCRE_ERROR_BADOFFSET      (-24)
#define PCRE_ERROR_SHORTUTF8      (-25)
#define PCRE_ERROR_RECURSELOOP    (-26)
#define PCRE_ERROR_JIT_STACKLIMIT (-27)

 

#define PCRE_UTF8_ERR0               0
#define PCRE_UTF8_ERR1               1
#define PCRE_UTF8_ERR2               2
#define PCRE_UTF8_ERR3               3
#define PCRE_UTF8_ERR4               4
#define PCRE_UTF8_ERR5               5
#define PCRE_UTF8_ERR6               6
#define PCRE_UTF8_ERR7               7
#define PCRE_UTF8_ERR8               8
#define PCRE_UTF8_ERR9               9
#define PCRE_UTF8_ERR10             10
#define PCRE_UTF8_ERR11             11
#define PCRE_UTF8_ERR12             12
#define PCRE_UTF8_ERR13             13
#define PCRE_UTF8_ERR14             14
#define PCRE_UTF8_ERR15             15
#define PCRE_UTF8_ERR16             16
#define PCRE_UTF8_ERR17             17
#define PCRE_UTF8_ERR18             18
#define PCRE_UTF8_ERR19             19
#define PCRE_UTF8_ERR20             20
#define PCRE_UTF8_ERR21             21

 

#define PCRE_INFO_OPTIONS            0
#define PCRE_INFO_SIZE               1
#define PCRE_INFO_CAPTURECOUNT       2
#define PCRE_INFO_BACKREFMAX         3
#define PCRE_INFO_FIRSTBYTE          4
#define PCRE_INFO_FIRSTCHAR          4   
#define PCRE_INFO_FIRSTTABLE         5
#define PCRE_INFO_LASTLITERAL        6
#define PCRE_INFO_NAMEENTRYSIZE      7
#define PCRE_INFO_NAMECOUNT          8
#define PCRE_INFO_NAMETABLE          9
#define PCRE_INFO_STUDYSIZE         10
#define PCRE_INFO_DEFAULT_TABLES    11
#define PCRE_INFO_OKPARTIAL         12
#define PCRE_INFO_JCHANGED          13
#define PCRE_INFO_HASCRORLF         14
#define PCRE_INFO_MINLENGTH         15
#define PCRE_INFO_JIT               16
#define PCRE_INFO_JITSIZE           17

 

#define PCRE_CONFIG_UTF8                    0
#define PCRE_CONFIG_NEWLINE                 1
#define PCRE_CONFIG_LINK_SIZE               2
#define PCRE_CONFIG_POSIX_MALLOC_THRESHOLD  3
#define PCRE_CONFIG_MATCH_LIMIT             4
#define PCRE_CONFIG_STACKRECURSE            5
#define PCRE_CONFIG_UNICODE_PROPERTIES      6
#define PCRE_CONFIG_MATCH_LIMIT_RECURSION   7
#define PCRE_CONFIG_BSR                     8
#define PCRE_CONFIG_JIT                     9

 

#define PCRE_STUDY_JIT_COMPILE            0x0001

 

#define PCRE_EXTRA_STUDY_DATA             0x0001
#define PCRE_EXTRA_MATCH_LIMIT            0x0002
#define PCRE_EXTRA_CALLOUT_DATA           0x0004
#define PCRE_EXTRA_TABLES                 0x0008
#define PCRE_EXTRA_MATCH_LIMIT_RECURSION  0x0010
#define PCRE_EXTRA_MARK                   0x0020
#define PCRE_EXTRA_EXECUTABLE_JIT         0x0040

 

struct real_pcre;                  
typedef struct real_pcre pcre;

struct real_pcre_jit_stack;        
typedef struct real_pcre_jit_stack pcre_jit_stack;

 

#ifndef PCRE_SPTR
#define PCRE_SPTR const char *
#endif

 

typedef struct pcre_extra {
  unsigned long int flags;         
  void *study_data;                
  unsigned long int match_limit;   
  void *callout_data;              
  const unsigned char *tables;     
  unsigned long int match_limit_recursion;  
  unsigned char **mark;            
  void *executable_jit;            
} pcre_extra;

 

typedef struct pcre_callout_block {
  int          version;            
   
  int          callout_number;     
  int         *offset_vector;      
  PCRE_SPTR    subject;            
  int          subject_length;     
  int          start_match;        
  int          current_position;   
  int          capture_top;        
  int          capture_last;       
  void        *callout_data;       
   
  int          pattern_position;   
  int          next_item_length;   
   
  const unsigned char *mark;       
   
} pcre_callout_block;

 

#ifndef VPCOMPAT
PCRE_EXP_DECL void *(*pcre_malloc)(size_t);
PCRE_EXP_DECL void  (*pcre_free)(void *);
PCRE_EXP_DECL void *(*pcre_stack_malloc)(size_t);
PCRE_EXP_DECL void  (*pcre_stack_free)(void *);
PCRE_EXP_DECL int   (*pcre_callout)(pcre_callout_block *);
#else    
PCRE_EXP_DECL void *pcre_malloc(size_t);
PCRE_EXP_DECL void  pcre_free(void *);
PCRE_EXP_DECL void *pcre_stack_malloc(size_t);
PCRE_EXP_DECL void  pcre_stack_free(void *);
PCRE_EXP_DECL int   pcre_callout(pcre_callout_block *);
#endif   

 

typedef pcre_jit_stack *(*pcre_jit_callback)(void *);

 

PCRE_EXP_DECL pcre *pcre_compile(const char *, int, const char **, int *,
                  const unsigned char *);
PCRE_EXP_DECL pcre *pcre_compile2(const char *, int, int *, const char **,
                  int *, const unsigned char *);
PCRE_EXP_DECL int  pcre_config(int, void *);
PCRE_EXP_DECL int  pcre_copy_named_substring(const pcre *, const char *,
                  int *, int, const char *, char *, int);
PCRE_EXP_DECL int  pcre_copy_substring(const char *, int *, int, int, char *,
                  int);
PCRE_EXP_DECL int  pcre_dfa_exec(const pcre *, const pcre_extra *,
                  const char *, int, int, int, int *, int , int *, int);
PCRE_EXP_DECL int  pcre_exec(const pcre *, const pcre_extra *, PCRE_SPTR,
                   int, int, int, int *, int);
PCRE_EXP_DECL void pcre_free_substring(const char *);
PCRE_EXP_DECL void pcre_free_substring_list(const char **);
PCRE_EXP_DECL int  pcre_fullinfo(const pcre *, const pcre_extra *, int,
                  void *);
PCRE_EXP_DECL int  pcre_get_named_substring(const pcre *, const char *,
                  int *, int, const char *, const char **);
PCRE_EXP_DECL int  pcre_get_stringnumber(const pcre *, const char *);
PCRE_EXP_DECL int  pcre_get_stringtable_entries(const pcre *, const char *,
                  char **, char **);
PCRE_EXP_DECL int  pcre_get_substring(const char *, int *, int, int,
                  const char **);
PCRE_EXP_DECL int  pcre_get_substring_list(const char *, int *, int,
                  const char ***);
PCRE_EXP_DECL int  pcre_info(const pcre *, int *, int *);
PCRE_EXP_DECL const unsigned char *pcre_maketables(void);
PCRE_EXP_DECL int  pcre_refcount(pcre *, int);
PCRE_EXP_DECL pcre_extra *pcre_study(const pcre *, int, const char **);
PCRE_EXP_DECL void pcre_free_study(pcre_extra *);
PCRE_EXP_DECL const char *pcre_version(void);

 

PCRE_EXP_DECL pcre_jit_stack *pcre_jit_stack_alloc(int, int);
PCRE_EXP_DECL void pcre_jit_stack_free(pcre_jit_stack *);
PCRE_EXP_DECL void pcre_assign_jit_stack(pcre_extra *, pcre_jit_callback, void *);

#ifdef __cplusplus
}   
#endif

#endif  
 

#ifndef _UCP_H
#define _UCP_H

 

 

enum {
  ucp_C,      
  ucp_L,      
  ucp_M,      
  ucp_N,      
  ucp_P,      
  ucp_S,      
  ucp_Z       
};
#endif
#ifdef VPCOMPAT
#define strncmp(s1,s2,m) _strncmp(s1,s2,m)
#define memmove(d,s,n)   _memmove(d,s,n)
#else
#ifndef HAVE_MEMMOVE
#undef  memmove
#ifdef HAVE_BCOPY
#define memmove(a, b, c) bcopy(b, a, c)
#else
#define memmove(a, b, c) pcre_memmove(a, b, c)
#endif
#endif
#endif
#if LINK_SIZE == 2
#elif LINK_SIZE == 3
#elif LINK_SIZE == 4
#else
#error LINK_SIZE must be either 2, 3, or 4
#endif
#ifndef SUPPORT_UTF8
#else
#endif
#ifndef offsetof
#define offsetof(p_type,field) ((size_t)&(((p_type *)0)->field))
#endif
typedef int BOOL;
#ifndef FALSE
#define FALSE   0
#define TRUE    1
#endif
#ifndef SUPPORT_UTF8
#define CHAR_HT                     '\t'
#define CHAR_FF                     '\f'
#define CHAR_CR                     '\r'
#define CHAR_NL                     '\n'
#ifdef EBCDIC
#define CHAR_ESC                    '\047'
#else
#define CHAR_ESC                    '\033'
#endif
#define CHAR_EXCLAMATION_MARK       '!'
#define CHAR_NUMBER_SIGN            '#'
#define CHAR_APOSTROPHE             '\''
#define CHAR_LEFT_PARENTHESIS       '('
#define CHAR_RIGHT_PARENTHESIS      ')'
#define CHAR_ASTERISK               '*'
#define CHAR_LESS_THAN_SIGN         '<'
#define CHAR_EQUALS_SIGN            '='
#define CHAR_GREATER_THAN_SIGN      '>'
#define CHAR_QUESTION_MARK          '?'
#define CHAR_E                      'E'
#define CHAR_P                      'P'
#define CHAR_Q                      'Q'
#define CHAR_LEFT_SQUARE_BRACKET    '['
#define CHAR_BACKSLASH              '\\'
#define CHAR_RIGHT_SQUARE_BRACKET   ']'
#define CHAR_CIRCUMFLEX_ACCENT      '^'
#define CHAR_VERTICAL_LINE          '|'
#ifdef EBCDIC
#else
#endif
#define STR_E                       "E"
#define STR_Q                       "Q"
#define STR_BACKSLASH               "\\"
#else
#define CHAR_HT                     '\011'
#define CHAR_FF                     '\014'
#define CHAR_CR                     '\015'
#define CHAR_NL                     '\012'
#define CHAR_ESC                    '\033'
#define CHAR_EXCLAMATION_MARK       '\041'
#define CHAR_NUMBER_SIGN            '\043'
#define CHAR_APOSTROPHE             '\047'
#define CHAR_LEFT_PARENTHESIS       '\050'
#define CHAR_RIGHT_PARENTHESIS      '\051'
#define CHAR_ASTERISK               '\052'
#define CHAR_LESS_THAN_SIGN         '\074'
#define CHAR_EQUALS_SIGN            '\075'
#define CHAR_GREATER_THAN_SIGN      '\076'
#define CHAR_QUESTION_MARK          '\077'
#define CHAR_E                      '\105'
#define CHAR_P                      '\120'
#define CHAR_Q                      '\121'
#define CHAR_LEFT_SQUARE_BRACKET    '\133'
#define CHAR_BACKSLASH              '\134'
#define CHAR_RIGHT_SQUARE_BRACKET   '\135'
#define CHAR_CIRCUMFLEX_ACCENT      '\136'
#define CHAR_VERTICAL_LINE          '\174'
#define STR_E                       "\105"
#define STR_Q                       "\121"
#define STR_BACKSLASH               "\134"
#endif
#ifndef ESC_e
#define ESC_e CHAR_ESC
#endif
#ifndef ESC_f
#define ESC_f CHAR_FF
#endif
#ifndef ESC_n
#define ESC_n CHAR_NL
#endif
#ifndef ESC_r
#define ESC_r CHAR_CR
#endif
#ifndef ESC_tee
#define ESC_tee CHAR_HT
#endif
typedef struct real_pcre {
  pcre_uint32 magic_number;
  pcre_uint32 size;                
  pcre_uint32 options;             
  pcre_uint16 flags;               
  pcre_uint16 dummy1;              
  pcre_uint16 top_bracket;
  pcre_uint16 top_backref;
  pcre_uint16 first_byte;
  pcre_uint16 req_byte;
  pcre_uint16 name_table_offset;   
  pcre_uint16 name_entry_size;     
  pcre_uint16 name_count;          
  pcre_uint16 ref_count;           

  const unsigned char *tables;     
  const unsigned char *nullpad;    
} real_pcre;
typedef struct open_capitem {
  struct open_capitem *next;     
  pcre_uint16 number;            
  pcre_uint16 flag;              
} open_capitem;
typedef struct compile_data {
  const uschar *lcc;             
  const uschar *fcc;             
  const uschar *cbits;           
  const uschar *ctypes;          
  const uschar *start_workspace; 
  const uschar *start_code;      
  const uschar *start_pattern;   
  const uschar *end_pattern;     
  open_capitem *open_caps;       
  uschar *hwm;                   
  uschar *name_table;            
  int  names_found;              
  int  name_entry_size;          
  int  workspace_size;           
  int  bracount;                 
  int  final_bracount;           
  int  top_backref;              
  unsigned int backref_map;      
  int  assert_depth;             
  int  external_options;         
  int  external_flags;           
  int  req_varyopt;              
  BOOL had_accept;               
  BOOL check_lookbehind;         
  int  nltype;                   
  int  nllen;                    
  uschar nl[4];                  
} compile_data;
#ifdef SUPPORT_JIT
#endif
extern BOOL          _pcre_is_newline(USPTR, int, USPTR, int *, BOOL);
#ifdef SUPPORT_JIT
#endif
#ifdef SUPPORT_JIT
#endif
#endif
#ifdef PCRE_DEBUG
#ifdef EBCDIC
#else
#endif
#endif
#ifndef EBCDIC
#else
#endif
#ifdef SUPPORT_UCP
#endif
#ifndef EBCDIC
#else
#endif
#ifdef SUPPORT_UCP
#endif

int
find_parens_sub(uschar **ptrptr, compile_data *cd, const uschar *name, int lorn,
  BOOL xmode, BOOL utf8, int *count)
{
uschar *ptr = *ptrptr;
int start_count = *count;
int hwm_count = start_count;
BOOL dup_parens = FALSE;

 

if (ptr[0] == CHAR_LEFT_PARENTHESIS)
  {
   

  if (ptr[1] == CHAR_ASTERISK) ptr += 2;

   

  else if (ptr[1] != CHAR_QUESTION_MARK)
    {
    *count += 1;
    if (name == NULL && *count == lorn) return *count;
    ptr++;
    }

   

  else if (ptr[2] == CHAR_VERTICAL_LINE)
    {
    ptr += 3;
    dup_parens = TRUE;
    }

   

  else if (ptr[2] == CHAR_NUMBER_SIGN)
    {
    for (ptr += 3; *ptr != 0; ptr++) if (*ptr == CHAR_RIGHT_PARENTHESIS) break;
    goto FAIL_EXIT;
    }

   

  else if (ptr[2] == CHAR_LEFT_PARENTHESIS)
    {
    ptr += 2;
    if (ptr[1] != CHAR_QUESTION_MARK)
      {
      while (*ptr != 0 && *ptr != CHAR_RIGHT_PARENTHESIS) ptr++;
      if (*ptr != 0) ptr++;
      }
    }

   

  else
    {
    ptr += 2;
    if (*ptr == CHAR_P) ptr++;                       

     

    if ((*ptr == CHAR_LESS_THAN_SIGN && ptr[1] != CHAR_EXCLAMATION_MARK &&
        ptr[1] != CHAR_EQUALS_SIGN) || *ptr == CHAR_APOSTROPHE)
      {
      int term;
      const uschar *thisname;
      *count += 1;
      if (name == NULL && *count == lorn) return *count;
      term = *ptr++;
      if (term == CHAR_LESS_THAN_SIGN) term = CHAR_GREATER_THAN_SIGN;
      thisname = ptr;
      while (*ptr != term) ptr++;
      if (name != NULL && lorn == ptr - thisname &&
          strncmp(name, thisname, lorn) == 0)
        return *count;
      term++;
      }
    }
  }

 

for (; ptr < cd->end_pattern; ptr++)
  {
   

  if (*ptr == CHAR_BACKSLASH)
    {
    if (*(++ptr) == 0) goto FAIL_EXIT;
    if (*ptr == CHAR_Q) for (;;)
      {
      while (*(++ptr) != 0 && *ptr != CHAR_BACKSLASH) {};
      if (*ptr == 0) goto FAIL_EXIT;
      if (*(++ptr) == CHAR_E) break;
      }
    continue;
    }

   

  if (*ptr == CHAR_LEFT_SQUARE_BRACKET)
    {
    BOOL negate_class = FALSE;
    for (;;)
      {
      if (ptr[1] == CHAR_BACKSLASH)
        {
        if (ptr[2] == CHAR_E)
          ptr+= 2;
        else if (strncmp(ptr+2,
                 STR_Q STR_BACKSLASH STR_E, 3) == 0)
          ptr += 4;
        else
          break;
        }
      else if (!negate_class && ptr[1] == CHAR_CIRCUMFLEX_ACCENT)
        {
        negate_class = TRUE;
        ptr++;
        }
      else break;
      }

     

    if (ptr[1] == CHAR_RIGHT_SQUARE_BRACKET &&
        (cd->external_options & PCRE_JAVASCRIPT_COMPAT) == 0)
      ptr++;

    while (*(++ptr) != CHAR_RIGHT_SQUARE_BRACKET)
      {
      if (*ptr == 0) return -1;
      if (*ptr == CHAR_BACKSLASH)
        {
        if (*(++ptr) == 0) goto FAIL_EXIT;
        if (*ptr == CHAR_Q) for (;;)
          {
          while (*(++ptr) != 0 && *ptr != CHAR_BACKSLASH) {};
          if (*ptr == 0) goto FAIL_EXIT;
          if (*(++ptr) == CHAR_E) break;
          }
        continue;
        }
      }
    continue;
    }

   

  if (xmode && *ptr == CHAR_NUMBER_SIGN)
    {
    ptr++;
    while (*ptr != 0)
      {
      if (IS_NEWLINE(ptr)) { ptr += cd->nllen - 1; break; }
      ptr++;
#ifdef SUPPORT_UTF8
      if (utf8) while ((*ptr & 0xc0) == 0x80) ptr++;
#endif
      }
    if (*ptr == 0) goto FAIL_EXIT;
    continue;
    }

   

  if (*ptr == CHAR_LEFT_PARENTHESIS)
    {
    int rc = find_parens_sub(&ptr, cd, name, lorn, xmode, utf8, count);
    if (rc > 0) return rc;
    if (*ptr == 0) goto FAIL_EXIT;
    }

  else if (*ptr == CHAR_RIGHT_PARENTHESIS)
    {
    if (dup_parens && *count < hwm_count) *count = hwm_count;
    goto FAIL_EXIT;
    }

  else if (*ptr == CHAR_VERTICAL_LINE && dup_parens)
    {
    if (*count > hwm_count) hwm_count = *count;
    *count = start_count;
    }
  }

FAIL_EXIT:
*ptrptr = ptr;
return -1;
}
