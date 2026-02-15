/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

// Global değişkenler
int line_num = 1;
int temp_count = 0;
int label_count = 0;
int semantic_errors = 0;

// AST düğüm türleri
typedef enum {
    NODE_PROGRAM, NODE_DECLARATION, NODE_ASSIGNMENT, NODE_EXPRESSION,
    NODE_BINARY_OP, NODE_UNARY_OP, NODE_IDENTIFIER, NODE_INTEGER,
    NODE_FLOAT, NODE_IF, NODE_FOR, NODE_WHILE, NODE_BLOCK
} NodeType;

// AST düğümü
typedef struct ASTNode {
    NodeType type;
    char* value;
    char* data_type;
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* third;
    struct ASTNode* next;
} ASTNode;

// Sembol tablosu
typedef struct symbol {
    char name[50];
    char type[20];
    char category[20];
    int line;
    struct symbol* next;
} Symbol;

Symbol* symbol_table = NULL;

// Fonksiyon bildirimleri
void yyerror(const char* s);
int yylex();
ASTNode* create_node(NodeType type, char* value);
void print_ast(ASTNode* node, int depth);
void add_symbol(char* name, char* type, char* category, int line);
Symbol* lookup_symbol(char* name);
void print_symbol_table();
void semantic_analysis(ASTNode* node);
void generate_code(ASTNode* node);
char* new_temp();
char* new_label();
char* get_type(ASTNode* node);
void type_check(ASTNode* left, ASTNode* right, char* op);


#line 129 "y.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    INTEGER = 258,                 /* INTEGER  */
    FLOAT = 259,                   /* FLOAT  */
    IDENTIFIER = 260,              /* IDENTIFIER  */
    INT_TYPE = 261,                /* INT_TYPE  */
    FLOAT_TYPE = 262,              /* FLOAT_TYPE  */
    IF = 263,                      /* IF  */
    ELSE = 264,                    /* ELSE  */
    FOR = 265,                     /* FOR  */
    WHILE = 266,                   /* WHILE  */
    RETURN = 267,                  /* RETURN  */
    MAIN = 268,                    /* MAIN  */
    PLUS = 269,                    /* PLUS  */
    MINUS = 270,                   /* MINUS  */
    MULTIPLY = 271,                /* MULTIPLY  */
    DIVIDE = 272,                  /* DIVIDE  */
    MODULO = 273,                  /* MODULO  */
    ASSIGN = 274,                  /* ASSIGN  */
    EQ = 275,                      /* EQ  */
    NE = 276,                      /* NE  */
    LT = 277,                      /* LT  */
    GT = 278,                      /* GT  */
    LE = 279,                      /* LE  */
    GE = 280,                      /* GE  */
    AND = 281,                     /* AND  */
    OR = 282,                      /* OR  */
    NOT = 283,                     /* NOT  */
    LPAREN = 284,                  /* LPAREN  */
    RPAREN = 285,                  /* RPAREN  */
    LBRACE = 286,                  /* LBRACE  */
    RBRACE = 287,                  /* RBRACE  */
    LBRACKET = 288,                /* LBRACKET  */
    RBRACKET = 289,                /* RBRACKET  */
    SEMICOLON = 290,               /* SEMICOLON  */
    COMMA = 291,                   /* COMMA  */
    UMINUS = 292                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define INTEGER 258
#define FLOAT 259
#define IDENTIFIER 260
#define INT_TYPE 261
#define FLOAT_TYPE 262
#define IF 263
#define ELSE 264
#define FOR 265
#define WHILE 266
#define RETURN 267
#define MAIN 268
#define PLUS 269
#define MINUS 270
#define MULTIPLY 271
#define DIVIDE 272
#define MODULO 273
#define ASSIGN 274
#define EQ 275
#define NE 276
#define LT 277
#define GT 278
#define LE 279
#define GE 280
#define AND 281
#define OR 282
#define NOT 283
#define LPAREN 284
#define RPAREN 285
#define LBRACE 286
#define RBRACE 287
#define LBRACKET 288
#define RBRACKET 289
#define SEMICOLON 290
#define COMMA 291
#define UMINUS 292

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 59 "parser.y"

    int ival;
    float fval;
    char sval[100];
    struct ASTNode* node;

#line 263 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INTEGER = 3,                    /* INTEGER  */
  YYSYMBOL_FLOAT = 4,                      /* FLOAT  */
  YYSYMBOL_IDENTIFIER = 5,                 /* IDENTIFIER  */
  YYSYMBOL_INT_TYPE = 6,                   /* INT_TYPE  */
  YYSYMBOL_FLOAT_TYPE = 7,                 /* FLOAT_TYPE  */
  YYSYMBOL_IF = 8,                         /* IF  */
  YYSYMBOL_ELSE = 9,                       /* ELSE  */
  YYSYMBOL_FOR = 10,                       /* FOR  */
  YYSYMBOL_WHILE = 11,                     /* WHILE  */
  YYSYMBOL_RETURN = 12,                    /* RETURN  */
  YYSYMBOL_MAIN = 13,                      /* MAIN  */
  YYSYMBOL_PLUS = 14,                      /* PLUS  */
  YYSYMBOL_MINUS = 15,                     /* MINUS  */
  YYSYMBOL_MULTIPLY = 16,                  /* MULTIPLY  */
  YYSYMBOL_DIVIDE = 17,                    /* DIVIDE  */
  YYSYMBOL_MODULO = 18,                    /* MODULO  */
  YYSYMBOL_ASSIGN = 19,                    /* ASSIGN  */
  YYSYMBOL_EQ = 20,                        /* EQ  */
  YYSYMBOL_NE = 21,                        /* NE  */
  YYSYMBOL_LT = 22,                        /* LT  */
  YYSYMBOL_GT = 23,                        /* GT  */
  YYSYMBOL_LE = 24,                        /* LE  */
  YYSYMBOL_GE = 25,                        /* GE  */
  YYSYMBOL_AND = 26,                       /* AND  */
  YYSYMBOL_OR = 27,                        /* OR  */
  YYSYMBOL_NOT = 28,                       /* NOT  */
  YYSYMBOL_LPAREN = 29,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 30,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 31,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 32,                    /* RBRACE  */
  YYSYMBOL_LBRACKET = 33,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 34,                  /* RBRACKET  */
  YYSYMBOL_SEMICOLON = 35,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 36,                     /* COMMA  */
  YYSYMBOL_UMINUS = 37,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 38,                  /* $accept  */
  YYSYMBOL_program = 39,                   /* program  */
  YYSYMBOL_declaration_list = 40,          /* declaration_list  */
  YYSYMBOL_declaration = 41,               /* declaration  */
  YYSYMBOL_variable_declaration = 42,      /* variable_declaration  */
  YYSYMBOL_statement_list = 43,            /* statement_list  */
  YYSYMBOL_statement = 44,                 /* statement  */
  YYSYMBOL_assignment_statement = 45,      /* assignment_statement  */
  YYSYMBOL_if_statement = 46,              /* if_statement  */
  YYSYMBOL_for_statement = 47,             /* for_statement  */
  YYSYMBOL_while_statement = 48,           /* while_statement  */
  YYSYMBOL_block = 49,                     /* block  */
  YYSYMBOL_arithmetic_expression = 50,     /* arithmetic_expression  */
  YYSYMBOL_term = 51,                      /* term  */
  YYSYMBOL_factor = 52                     /* factor  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   153

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  38
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  15
/* YYNRULES -- Number of rules.  */
#define YYNRULES  41
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  91

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   292


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    94,    94,   121,   122,   136,   140,   146,   152,   159,
     169,   170,   184,   185,   186,   187,   188,   189,   193,   201,
     207,   217,   231,   240,   248,   249,   255,   261,   267,   273,
     279,   285,   291,   300,   301,   307,   313,   322,   329,   336,
     340,   341
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INTEGER", "FLOAT",
  "IDENTIFIER", "INT_TYPE", "FLOAT_TYPE", "IF", "ELSE", "FOR", "WHILE",
  "RETURN", "MAIN", "PLUS", "MINUS", "MULTIPLY", "DIVIDE", "MODULO",
  "ASSIGN", "EQ", "NE", "LT", "GT", "LE", "GE", "AND", "OR", "NOT",
  "LPAREN", "RPAREN", "LBRACE", "RBRACE", "LBRACKET", "RBRACKET",
  "SEMICOLON", "COMMA", "UMINUS", "$accept", "program", "declaration_list",
  "declaration", "variable_declaration", "statement_list", "statement",
  "assignment_statement", "if_statement", "for_statement",
  "while_statement", "block", "arithmetic_expression", "term", "factor", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-40)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      -3,     5,    23,   -10,   -40,    -6,    -5,   -40,     4,    24,
      26,   -40,     3,    17,    34,    49,   -40,   -40,   -40,    51,
      16,    43,    45,     1,     1,   -40,   -40,   -40,    40,   -40,
     -40,   -40,   -40,    19,    -9,   -40,     1,     1,     1,     1,
      72,     1,   -40,   -40,    84,    47,   -40,     1,     1,     1,
       1,     1,     1,     1,     1,   -40,     1,     1,     1,   120,
     120,   120,    96,    51,    46,   108,   -40,   -40,    -9,    -9,
      -9,    -9,    -9,    -9,    -9,    -9,   -40,   -40,   -40,    56,
       1,    56,    71,    68,   -40,    56,    72,   -40,    54,    56,
     -40
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     1,     0,     0,     3,    10,     0,
       0,     4,     0,     0,     6,     7,     5,    37,    38,    39,
       0,     0,     0,     0,     0,    10,     2,    11,     0,    13,
      14,    15,    16,     0,    24,    33,     0,     0,     0,     0,
       0,     0,    39,    41,     0,     0,    12,     0,     0,     0,
       0,     0,     0,     0,     0,    17,     0,     0,     0,     8,
       9,    18,     0,     0,     0,     0,    40,    23,    25,    26,
      27,    28,    29,    30,    31,    32,    34,    35,    36,     0,
       0,     0,    19,     0,    22,     0,     0,    20,     0,     0,
      21
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -40,   -40,   -40,   -40,   -40,    61,   -16,   -39,   -40,   -40,
     -40,   -40,   -24,    99,   -21
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,     8,    11,    12,    13,    27,    28,    29,    30,
      31,    32,    33,    34,    35
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      44,    64,    43,     1,    17,    18,    42,    56,    57,    58,
       9,    10,    59,    60,    61,    62,    23,    65,     3,     5,
      17,    18,    19,     4,     6,    20,     7,    21,    22,    14,
      24,    15,    23,    47,    48,    76,    77,    78,    16,    49,
      50,    51,    52,    53,    54,    39,    24,    88,    25,    26,
      17,    18,    19,    36,    55,    20,    83,    21,    22,    17,
      18,    19,    23,    82,    20,    84,    21,    22,    37,    87,
      38,    23,    40,    90,    41,    46,    24,    63,    25,    67,
      85,    80,    47,    48,    89,    24,    45,    25,    49,    50,
      51,    52,    53,    54,     0,     0,     0,     0,    47,    48,
       0,     0,     0,    86,    49,    50,    51,    52,    53,    54,
      47,    48,     0,     0,    66,     0,    49,    50,    51,    52,
      53,    54,    47,    48,     0,     0,    79,     0,    49,    50,
      51,    52,    53,    54,    47,    48,     0,     0,    81,     0,
      49,    50,    51,    52,    53,    54,    68,    69,    70,    71,
      72,    73,    74,    75
};

static const yytype_int8 yycheck[] =
{
      24,    40,    23,     6,     3,     4,     5,    16,    17,    18,
       6,     7,    36,    37,    38,    39,    15,    41,    13,    29,
       3,     4,     5,     0,    30,     8,    31,    10,    11,     5,
      29,     5,    15,    14,    15,    56,    57,    58,    35,    20,
      21,    22,    23,    24,    25,    29,    29,    86,    31,    32,
       3,     4,     5,    19,    35,     8,    80,    10,    11,     3,
       4,     5,    15,    79,     8,    81,    10,    11,    19,    85,
      19,    15,    29,    89,    29,    35,    29,     5,    31,    32,
       9,    35,    14,    15,    30,    29,    25,    31,    20,    21,
      22,    23,    24,    25,    -1,    -1,    -1,    -1,    14,    15,
      -1,    -1,    -1,    35,    20,    21,    22,    23,    24,    25,
      14,    15,    -1,    -1,    30,    -1,    20,    21,    22,    23,
      24,    25,    14,    15,    -1,    -1,    30,    -1,    20,    21,
      22,    23,    24,    25,    14,    15,    -1,    -1,    30,    -1,
      20,    21,    22,    23,    24,    25,    47,    48,    49,    50,
      51,    52,    53,    54
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     6,    39,    13,     0,    29,    30,    31,    40,     6,
       7,    41,    42,    43,     5,     5,    35,     3,     4,     5,
       8,    10,    11,    15,    29,    31,    32,    44,    45,    46,
      47,    48,    49,    50,    51,    52,    19,    19,    19,    29,
      29,    29,     5,    52,    50,    43,    35,    14,    15,    20,
      21,    22,    23,    24,    25,    35,    16,    17,    18,    50,
      50,    50,    50,     5,    45,    50,    30,    32,    51,    51,
      51,    51,    51,    51,    51,    51,    52,    52,    52,    30,
      35,    30,    44,    50,    44,     9,    35,    44,    45,    30,
      44
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    38,    39,    40,    40,    41,    42,    42,    42,    42,
      43,    43,    44,    44,    44,    44,    44,    44,    45,    46,
      46,    47,    48,    49,    50,    50,    50,    50,    50,    50,
      50,    50,    50,    51,    51,    51,    51,    52,    52,    52,
      52,    52
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     8,     0,     2,     2,     2,     2,     4,     4,
       0,     2,     2,     1,     1,     1,     1,     2,     3,     5,
       7,     9,     5,     3,     1,     3,     3,     3,     3,     3,
       3,     3,     3,     1,     3,     3,     3,     1,     1,     1,
       3,     2
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: INT_TYPE MAIN LPAREN RPAREN LBRACE declaration_list statement_list RBRACE  */
#line 95 "parser.y"
    {
        (yyval.node) = create_node(NODE_PROGRAM, "main");
        (yyval.node)->left = (yyvsp[-2].node);   // declarations
        (yyval.node)->right = (yyvsp[-1].node);  // statements
        
        printf("\n=== SEMANTIC ANALYSIS ===\n");
        semantic_analysis((yyval.node));
        
        printf("\n=== SYMBOL TABLE ===\n");
        print_symbol_table();
        
        printf("\n=== ABSTRACT SYNTAX TREE ===\n");
        print_ast((yyval.node), 0);
        
        printf("\n=== INTERMEDIATE CODE GENERATION ===\n");
        generate_code((yyval.node));
        
        if (semantic_errors > 0) {
            printf("\nCompilation failed with %d semantic errors.\n", semantic_errors);
        } else {
            printf("\nCompilation successful!\n");
        }
    }
#line 1384 "y.tab.c"
    break;

  case 3: /* declaration_list: %empty  */
#line 121 "parser.y"
                { (yyval.node) = NULL; }
#line 1390 "y.tab.c"
    break;

  case 4: /* declaration_list: declaration_list declaration  */
#line 123 "parser.y"
    {
        if ((yyvsp[-1].node) == NULL) {
            (yyval.node) = (yyvsp[0].node);
        } else {
            ASTNode* temp = (yyvsp[-1].node);
            while (temp->next != NULL) temp = temp->next;
            temp->next = (yyvsp[0].node);
            (yyval.node) = (yyvsp[-1].node);
        }
    }
#line 1405 "y.tab.c"
    break;

  case 5: /* declaration: variable_declaration SEMICOLON  */
#line 136 "parser.y"
                                   { (yyval.node) = (yyvsp[-1].node); }
#line 1411 "y.tab.c"
    break;

  case 6: /* variable_declaration: INT_TYPE IDENTIFIER  */
#line 141 "parser.y"
    {
        (yyval.node) = create_node(NODE_DECLARATION, (yyvsp[0].sval));
        (yyval.node)->data_type = strdup("int");
        add_symbol((yyvsp[0].sval), "int", "variable", line_num);
    }
#line 1421 "y.tab.c"
    break;

  case 7: /* variable_declaration: FLOAT_TYPE IDENTIFIER  */
#line 147 "parser.y"
    {
        (yyval.node) = create_node(NODE_DECLARATION, (yyvsp[0].sval));
        (yyval.node)->data_type = strdup("float");
        add_symbol((yyvsp[0].sval), "float", "variable", line_num);
    }
#line 1431 "y.tab.c"
    break;

  case 8: /* variable_declaration: INT_TYPE IDENTIFIER ASSIGN arithmetic_expression  */
#line 153 "parser.y"
    {
        (yyval.node) = create_node(NODE_DECLARATION, (yyvsp[-2].sval));
        (yyval.node)->data_type = strdup("int");
        (yyval.node)->right = (yyvsp[0].node);
        add_symbol((yyvsp[-2].sval), "int", "variable", line_num);
    }
#line 1442 "y.tab.c"
    break;

  case 9: /* variable_declaration: FLOAT_TYPE IDENTIFIER ASSIGN arithmetic_expression  */
#line 160 "parser.y"
    {
        (yyval.node) = create_node(NODE_DECLARATION, (yyvsp[-2].sval));
        (yyval.node)->data_type = strdup("float");
        (yyval.node)->right = (yyvsp[0].node);
        add_symbol((yyvsp[-2].sval), "float", "variable", line_num);
    }
#line 1453 "y.tab.c"
    break;

  case 10: /* statement_list: %empty  */
#line 169 "parser.y"
                { (yyval.node) = NULL; }
#line 1459 "y.tab.c"
    break;

  case 11: /* statement_list: statement_list statement  */
#line 171 "parser.y"
    {
        if ((yyvsp[-1].node) == NULL) {
            (yyval.node) = (yyvsp[0].node);
        } else {
            ASTNode* temp = (yyvsp[-1].node);
            while (temp->next != NULL) temp = temp->next;
            temp->next = (yyvsp[0].node);
            (yyval.node) = (yyvsp[-1].node);
        }
    }
#line 1474 "y.tab.c"
    break;

  case 12: /* statement: assignment_statement SEMICOLON  */
#line 184 "parser.y"
                                   { (yyval.node) = (yyvsp[-1].node); }
#line 1480 "y.tab.c"
    break;

  case 13: /* statement: if_statement  */
#line 185 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1486 "y.tab.c"
    break;

  case 14: /* statement: for_statement  */
#line 186 "parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1492 "y.tab.c"
    break;

  case 15: /* statement: while_statement  */
#line 187 "parser.y"
                      { (yyval.node) = (yyvsp[0].node); }
#line 1498 "y.tab.c"
    break;

  case 16: /* statement: block  */
#line 188 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1504 "y.tab.c"
    break;

  case 17: /* statement: arithmetic_expression SEMICOLON  */
#line 189 "parser.y"
                                      { (yyval.node) = (yyvsp[-1].node); }
#line 1510 "y.tab.c"
    break;

  case 18: /* assignment_statement: IDENTIFIER ASSIGN arithmetic_expression  */
#line 194 "parser.y"
    {
        (yyval.node) = create_node(NODE_ASSIGNMENT, (yyvsp[-2].sval));
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1519 "y.tab.c"
    break;

  case 19: /* if_statement: IF LPAREN arithmetic_expression RPAREN statement  */
#line 202 "parser.y"
    {
        (yyval.node) = create_node(NODE_IF, "if");
        (yyval.node)->left = (yyvsp[-2].node);   // condition
        (yyval.node)->right = (yyvsp[0].node);  // then statement
    }
#line 1529 "y.tab.c"
    break;

  case 20: /* if_statement: IF LPAREN arithmetic_expression RPAREN statement ELSE statement  */
#line 208 "parser.y"
    {
        (yyval.node) = create_node(NODE_IF, "if");
        (yyval.node)->left = (yyvsp[-4].node);   // condition
        (yyval.node)->right = (yyvsp[-2].node);  // then statement
        (yyval.node)->third = (yyvsp[0].node);  // else statement
    }
#line 1540 "y.tab.c"
    break;

  case 21: /* for_statement: FOR LPAREN assignment_statement SEMICOLON arithmetic_expression SEMICOLON assignment_statement RPAREN statement  */
#line 218 "parser.y"
    {
        (yyval.node) = create_node(NODE_FOR, "for");
        (yyval.node)->left = (yyvsp[-6].node);   // initialization
        // Condition ve increment için bir wrapper node oluştur
        ASTNode* wrapper = create_node(NODE_EXPRESSION, "for_wrapper");
        wrapper->left = (yyvsp[-4].node);  // condition
        wrapper->right = (yyvsp[-2].node); // increment
        (yyval.node)->right = wrapper;
        (yyval.node)->third = (yyvsp[0].node);  // body
    }
#line 1555 "y.tab.c"
    break;

  case 22: /* while_statement: WHILE LPAREN arithmetic_expression RPAREN statement  */
#line 232 "parser.y"
    {
        (yyval.node) = create_node(NODE_WHILE, "while");
        (yyval.node)->left = (yyvsp[-2].node);   // condition
        (yyval.node)->right = (yyvsp[0].node);  // body
    }
#line 1565 "y.tab.c"
    break;

  case 23: /* block: LBRACE statement_list RBRACE  */
#line 241 "parser.y"
    {
        (yyval.node) = create_node(NODE_BLOCK, "block");
        (yyval.node)->left = (yyvsp[-1].node);
    }
#line 1574 "y.tab.c"
    break;

  case 24: /* arithmetic_expression: term  */
#line 248 "parser.y"
         { (yyval.node) = (yyvsp[0].node); }
#line 1580 "y.tab.c"
    break;

  case 25: /* arithmetic_expression: arithmetic_expression PLUS term  */
#line 250 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "+");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1590 "y.tab.c"
    break;

  case 26: /* arithmetic_expression: arithmetic_expression MINUS term  */
#line 256 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "-");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1600 "y.tab.c"
    break;

  case 27: /* arithmetic_expression: arithmetic_expression EQ term  */
#line 262 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "==");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1610 "y.tab.c"
    break;

  case 28: /* arithmetic_expression: arithmetic_expression NE term  */
#line 268 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "!=");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1620 "y.tab.c"
    break;

  case 29: /* arithmetic_expression: arithmetic_expression LT term  */
#line 274 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "<");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1630 "y.tab.c"
    break;

  case 30: /* arithmetic_expression: arithmetic_expression GT term  */
#line 280 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, ">");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1640 "y.tab.c"
    break;

  case 31: /* arithmetic_expression: arithmetic_expression LE term  */
#line 286 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "<=");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1650 "y.tab.c"
    break;

  case 32: /* arithmetic_expression: arithmetic_expression GE term  */
#line 292 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, ">=");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1660 "y.tab.c"
    break;

  case 33: /* term: factor  */
#line 300 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1666 "y.tab.c"
    break;

  case 34: /* term: term MULTIPLY factor  */
#line 302 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "*");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1676 "y.tab.c"
    break;

  case 35: /* term: term DIVIDE factor  */
#line 308 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "/");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1686 "y.tab.c"
    break;

  case 36: /* term: term MODULO factor  */
#line 314 "parser.y"
    {
        (yyval.node) = create_node(NODE_BINARY_OP, "%");
        (yyval.node)->left = (yyvsp[-2].node);
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1696 "y.tab.c"
    break;

  case 37: /* factor: INTEGER  */
#line 323 "parser.y"
    {
        (yyval.node) = create_node(NODE_INTEGER, NULL);
        (yyval.node)->value = malloc(20);
        sprintf((yyval.node)->value, "%d", (yyvsp[0].ival));
        (yyval.node)->data_type = strdup("int");
    }
#line 1707 "y.tab.c"
    break;

  case 38: /* factor: FLOAT  */
#line 330 "parser.y"
    {
        (yyval.node) = create_node(NODE_FLOAT, NULL);
        (yyval.node)->value = malloc(20);
        sprintf((yyval.node)->value, "%.2f", (yyvsp[0].fval));
        (yyval.node)->data_type = strdup("float");
    }
#line 1718 "y.tab.c"
    break;

  case 39: /* factor: IDENTIFIER  */
#line 337 "parser.y"
    {
        (yyval.node) = create_node(NODE_IDENTIFIER, (yyvsp[0].sval));
    }
#line 1726 "y.tab.c"
    break;

  case 40: /* factor: LPAREN arithmetic_expression RPAREN  */
#line 340 "parser.y"
                                          { (yyval.node) = (yyvsp[-1].node); }
#line 1732 "y.tab.c"
    break;

  case 41: /* factor: MINUS factor  */
#line 342 "parser.y"
    {
        (yyval.node) = create_node(NODE_UNARY_OP, "-");
        (yyval.node)->right = (yyvsp[0].node);
    }
#line 1741 "y.tab.c"
    break;


#line 1745 "y.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 348 "parser.y"


// AST fonksiyonları
ASTNode* create_node(NodeType type, char* value) {
    ASTNode* node = malloc(sizeof(ASTNode));
    node->type = type;
    node->value = value ? strdup(value) : NULL;
    node->data_type = NULL;
    node->left = NULL;
    node->right = NULL;
    node->third = NULL;
    node->next = NULL;
    return node;
}

void print_ast(ASTNode* node, int depth) {
    if (node == NULL) return;
    
    for (int i = 0; i < depth; i++) printf("  ");
    
    switch (node->type) {
        case NODE_PROGRAM: printf("PROGRAM: %s\n", node->value); break;
        case NODE_DECLARATION: printf("DECLARATION: %s (%s)\n", node->value, node->data_type); break;
        case NODE_ASSIGNMENT: printf("ASSIGNMENT: %s\n", node->value); break;
        case NODE_BINARY_OP: printf("BINARY_OP: %s\n", node->value); break;
        case NODE_UNARY_OP: printf("UNARY_OP: %s\n", node->value); break;
        case NODE_IDENTIFIER: printf("IDENTIFIER: %s\n", node->value); break;
        case NODE_INTEGER: printf("INTEGER: %s\n", node->value); break;
        case NODE_FLOAT: printf("FLOAT: %s\n", node->value); break;
        case NODE_IF: printf("IF\n"); break;
        case NODE_FOR: printf("FOR\n"); break;
        case NODE_WHILE: printf("WHILE\n"); break;
        case NODE_BLOCK: printf("BLOCK\n"); break;
        default: printf("UNKNOWN\n"); break;
    }
    
    print_ast(node->left, depth + 1);
    print_ast(node->right, depth + 1);
    print_ast(node->third, depth + 1);
    print_ast(node->next, depth);
}

// Sembol tablosu fonksiyonları
void add_symbol(char* name, char* type, char* category, int line) {
    // Çoklu tanım kontrolü
    if (lookup_symbol(name) != NULL) {
        printf("Semantic Error: Variable '%s' already declared at line %d\n", name, line);
        semantic_errors++;
        return;
    }
    
    Symbol* new_symbol = malloc(sizeof(Symbol));
    strcpy(new_symbol->name, name);
    strcpy(new_symbol->type, type);
    strcpy(new_symbol->category, category);
    new_symbol->line = line;
    new_symbol->next = symbol_table;
    symbol_table = new_symbol;
}

Symbol* lookup_symbol(char* name) {
    Symbol* current = symbol_table;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void print_symbol_table() {
    printf("%-15s %-10s %-15s %-10s\n", "Name", "Type", "Category", "Line");
    printf("------------------------------------------------\n");
    
    Symbol* current = symbol_table;
    while (current != NULL) {
        printf("%-15s %-10s %-15s %-10d\n", 
               current->name, current->type, current->category, current->line);
        current = current->next;
    }
}

// Anlamsal analiz
void semantic_analysis(ASTNode* node) {
    if (node == NULL) return;
    
    switch (node->type) {
        case NODE_IDENTIFIER: {
            Symbol* sym = lookup_symbol(node->value);
            if (sym == NULL) {
                printf("Semantic Error: Undeclared variable '%s' at line %d\n", 
                       node->value, line_num);
                semantic_errors++;
            } else {
                node->data_type = strdup(sym->type);
            }
            break;
        }
        case NODE_ASSIGNMENT: {
            Symbol* sym = lookup_symbol(node->value);
            if (sym == NULL) {
                printf("Semantic Error: Undeclared variable '%s' at line %d\n", 
                       node->value, line_num);
                semantic_errors++;
            } else {
                semantic_analysis(node->right);
                type_check(node, node->right, "=");
            }
            break;
        }
        case NODE_BINARY_OP: {
            semantic_analysis(node->left);
            semantic_analysis(node->right);
            type_check(node->left, node->right, node->value);
            
            // Sonuç tipini belirle
            char* left_type = get_type(node->left);
            char* right_type = get_type(node->right);
            
            if (left_type && right_type) {
                if (strcmp(left_type, "float") == 0 || strcmp(right_type, "float") == 0) {
                    node->data_type = strdup("float");
                } else {
                    node->data_type = strdup("int");
                }
            }
            break;
        }
    }
    
    semantic_analysis(node->left);
    semantic_analysis(node->right);
    semantic_analysis(node->third);
    semantic_analysis(node->next);
}

char* get_type(ASTNode* node) {
    if (node == NULL) return NULL;
    return node->data_type;
}

void type_check(ASTNode* left, ASTNode* right, char* op) {
    char* left_type = get_type(left);
    char* right_type = get_type(right);
    
    if (left_type && right_type) {
        if (strcmp(op, "%") == 0) {
            if (strcmp(left_type, "float") == 0 || strcmp(right_type, "float") == 0) {
                printf("Semantic Error: Modulo operation not allowed with float operands at line %d\n", line_num);
                semantic_errors++;
            }
        }
    }
}

// Ara kod üretimi
char* new_temp() {
    char* temp = malloc(10);
    sprintf(temp, "t%d", temp_count++);
    return temp;
}

char* new_label() {
    char* label = malloc(10);
    sprintf(label, "L%d", label_count++);
    return label;
}

void generate_code(ASTNode* node) {
    if (node == NULL) return;
    
    switch (node->type) {
        case NODE_PROGRAM:
            printf("// Generated Three-Address Code\n");
            printf("BEGIN MAIN\n");
            generate_code(node->left);  // declarations
            generate_code(node->right); // statements
            printf("END MAIN\n");
            break;
            
        case NODE_DECLARATION:
            if (node->right != NULL) {
                generate_code(node->right);
                printf("%s = %s\n", node->value, 
                       node->right->type == NODE_IDENTIFIER ? node->right->value : 
                       new_temp());
            }
            break;
            
        case NODE_ASSIGNMENT:
            generate_code(node->right);
            printf("%s = %s\n", node->value, 
                   node->right->type == NODE_IDENTIFIER ? node->right->value : 
                   new_temp());
            break;
            
        case NODE_BINARY_OP: {
            generate_code(node->left);
            generate_code(node->right);
            char* temp = new_temp();
            char* left_val = (node->left->type == NODE_IDENTIFIER || 
                             node->left->type == NODE_INTEGER || 
                             node->left->type == NODE_FLOAT) ? 
                             node->left->value : new_temp();
            char* right_val = (node->right->type == NODE_IDENTIFIER || 
                              node->right->type == NODE_INTEGER || 
                              node->right->type == NODE_FLOAT) ? 
                              node->right->value : new_temp();
            printf("%s = %s %s %s\n", temp, left_val, node->value, right_val);
            break;
        }
            
        case NODE_IF: {
            generate_code(node->left); // condition
            char* false_label = new_label();
            char* end_label = new_label();
            printf("IF NOT %s GOTO %s\n", 
                   node->left->type == NODE_IDENTIFIER ? node->left->value : new_temp(), 
                   false_label);
            generate_code(node->right); // then
            if (node->third) {
                printf("GOTO %s\n", end_label);
                printf("%s:\n", false_label);
                generate_code(node->third); // else
                printf("%s:\n", end_label);
            } else {
                printf("%s:\n", false_label);
            }
            break;
        }
            
        case NODE_FOR: {
            char* loop_label = new_label();
            char* end_label = new_label();
            
            generate_code(node->left); // initialization
            printf("%s:\n", loop_label);
            
            if (node->right && node->right->left) {
                generate_code(node->right->left); // condition
                printf("IF NOT %s GOTO %s\n", new_temp(), end_label);
            }
            
            generate_code(node->third); // body
            
            if (node->right && node->right->right) {
                generate_code(node->right->right); // increment
            }
            
            printf("GOTO %s\n", loop_label);
            printf("%s:\n", end_label);
            break;
        }
            
        case NODE_WHILE: {
            char* loop_label = new_label();
            char* end_label = new_label();
            
            printf("%s:\n", loop_label);
            generate_code(node->left); // condition
            printf("IF NOT %s GOTO %s\n", new_temp(), end_label);
            generate_code(node->right); // body
            printf("GOTO %s\n", loop_label);
            printf("%s:\n", end_label);
            break;
        }
    }
    
    generate_code(node->next);
}

void yyerror(const char* s) {
    printf("Parse Error: %s at line %d\n", s, line_num);
}

int main() {
    printf("C Compiler with Lex and Yacc\n");
    printf("=============================\n");
    printf("Enter your C code (Ctrl+D to finish):\n");
    
    return yyparse();
}
