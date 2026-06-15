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
#line 19 "sipgen\\metasrc\\parser.y"

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "sip.h"


#define MAX_NESTED_IF       10
#define MAX_NESTED_SCOPE    10

#define inMainModule()      (currentSpec->module == currentModule || currentModule->container != NULL)


static sipSpec *currentSpec;            /* The current spec being parsed. */
static int strictParse;                 /* Set if the platform is enforced. */
static stringList *backstops;           /* The list of backstops. */
static stringList *neededQualifiers;    /* The list of required qualifiers. */
static stringList *excludedQualifiers;  /* The list of excluded qualifiers. */
static moduleDef *currentModule;        /* The current module being parsed. */
static mappedTypeDef *currentMappedType;    /* The current mapped type. */
static enumDef *currentEnum;            /* The current enum being parsed. */
static int sectionFlags;                /* The current section flags. */
static int currentOverIsVirt;           /* Set if the overload is virtual. */
static int currentCtorIsExplicit;       /* Set if the ctor is explicit. */
static int currentIsStatic;             /* Set if the current is static. */
static int currentIsSignal;             /* Set if the current is Q_SIGNAL. */
static int currentIsSlot;               /* Set if the current is Q_SLOT. */
static int currentIsTemplate;           /* Set if the current is a template. */
static char *previousFile;              /* The file just parsed. */
static parserContext currentContext;    /* The current context. */
static int stackPtr;                    /* The stack pointer. */
static int skipStack[MAX_NESTED_IF];    /* Stack of skip flags. */
static classDef *scopeStack[MAX_NESTED_SCOPE];  /* The scope stack. */
static int sectFlagsStack[MAX_NESTED_SCOPE];    /* The section flags stack. */
static int currentScopeIdx;             /* The scope stack index. */
static int currentTimelineOrder;        /* The current timeline order. */
static classList *currentSupers;        /* The current super-class list. */
static platformDef *currentPlatforms;   /* The current platforms list. */
static platformDef *platformStack[MAX_NESTED_IF];   /* Stack of platforms. */
static KwArgs defaultKwArgs;            /* The default keyword arguments support. */
static int makeProtPublic;              /* Treat protected items as public. */
static int parsingCSignature;           /* An explicit C/C++ signature is being parsed. */


static const char *getPythonName(moduleDef *mod, optFlags *optflgs,
        const char *cname);
static classDef *findClass(sipSpec *pt, ifaceFileType iftype,
        apiVersionRangeDef *api_range, scopedNameDef *fqname, int tmpl_arg);
static classDef *findClassWithInterface(sipSpec *pt, ifaceFileDef *iff,
        int tmpl_arg);
static classDef *newClass(sipSpec *pt, ifaceFileType iftype,
        apiVersionRangeDef *api_range, scopedNameDef *snd,
        const char *virt_error_handler, typeHintDef *typehint_in,
        typeHintDef *typehint_out, const char *typehint_value);
static void finishClass(sipSpec *, moduleDef *, classDef *, optFlags *);
static exceptionDef *findException(sipSpec *pt, scopedNameDef *fqname, int new);
static mappedTypeDef *newMappedType(sipSpec *,argDef *, optFlags *);
static enumDef *newEnum(sipSpec *pt, moduleDef *mod, mappedTypeDef *mt_scope,
        char *name, optFlags *of, int flags, int isscoped);
static void instantiateClassTemplate(sipSpec *pt, moduleDef *mod,
        classDef *scope, scopedNameDef *fqname, classTmplDef *tcd,
        templateDef *td, const char *pyname, int use_template_name,
        docstringDef *docstring);
static void newTypedef(sipSpec *, moduleDef *, char *, argDef *, optFlags *,
        docstringDef *);
static void newVar(sipSpec *pt, moduleDef *mod, char *name, int isstatic,
        argDef *type, optFlags *of, codeBlock *acode, codeBlock *gcode,
        codeBlock *scode, int section);
static void newCtor(moduleDef *, char *, int, signatureDef *, optFlags *,
                    codeBlock *, throwArgs *, signatureDef *, int,
                    docstringDef *, codeBlock *);
static void newFunction(sipSpec *, moduleDef *, classDef *, ifaceFileDef *,
        mappedTypeDef *, int, int, int, int, int, char *, signatureDef *, int,
        int, optFlags *, codeBlock *, codeBlock *, codeBlock *, throwArgs *,
        signatureDef *, docstringDef *, int, codeBlock *);
static optFlag *findOptFlag(optFlags *flgs, const char *name);
static optFlag *getOptFlag(optFlags *flgs, const char *name, flagType ft);
static memberDef *findFunction(sipSpec *, moduleDef *, classDef *,
        ifaceFileDef *, mappedTypeDef *, const char *, int, int, int);
static void checkAttributes(sipSpec *, moduleDef *, classDef *,
        mappedTypeDef *, const char *, int);
static void newModule(FILE *fp, const char *filename);
static moduleDef *allocModule();
static void parseFile(FILE *fp, const char *name, moduleDef *prevmod,
        int optional);
static void handleEOF(void);
static void handleEOM(void);
static qualDef *findQualifier(const char *name);
static const char *getInt(const char *cp, int *ip);
static scopedNameDef *text2scopedName(ifaceFileDef *scope, char *text);
static scopedNameDef *scopeScopedName(ifaceFileDef *scope,
        scopedNameDef *name);
static void pushScope(classDef *);
static void popScope(void);
static classDef *currentScope(void);
static void newQualifier(moduleDef *, int, int, int, const char *, qualType);
static qualDef *allocQualifier(moduleDef *, int, int, int, const char *,
        qualType);
static void newImport(const char *filename);
static int timePeriod(const char *lname, const char *uname);
static int platOrFeature(char *name, int optnot);
static void addPlatform(qualDef *qd);
static int notSkipping(void);
static void getHooks(optFlags *,char **,char **);
static int getTransfer(optFlags *optflgs);
static int getReleaseGIL(optFlags *optflgs);
static int getHoldGIL(optFlags *optflgs);
static int getDeprecated(optFlags *optflgs);
static int getAllowNone(optFlags *optflgs);
static int getDisallowNone(optFlags *optflgs);
static const char *getVirtErrorHandler(optFlags *optflgs);
static const char *getDocType(optFlags *optflgs);
static const char *getTypeHintValue(optFlags *optflgs);
static void getTypeHints(optFlags *optflgs, typeHintDef **in,
        typeHintDef **out);
static int getNoTypeHint(optFlags *optflgs);
static void templateSignature(signatureDef *sd, int result, classTmplDef *tcd,
        templateDef *td, classDef *ncd, scopedNameDef *type_names,
        scopedNameDef *type_values);
static void templateType(argDef *ad, classTmplDef *tcd, templateDef *td,
        classDef *ncd, scopedNameDef *type_names, scopedNameDef *type_values);
static int search_back(const char *end, const char *start, const char *target);
static char *type2string(argDef *ad);
static char *scopedNameToString(scopedNameDef *name);
static void addUsedFromCode(sipSpec *pt, ifaceFileList **used, const char *sname);
static int sameName(scopedNameDef *snd, const char *sname);
static int stringFind(stringList *sl, const char *s);
static void setModuleName(sipSpec *pt, moduleDef *mod, const char *fullname);
static int foundInScope(scopedNameDef *fq_name, scopedNameDef *rel_name);
static void defineClass(scopedNameDef *snd, classList *supers, optFlags *of);
static classDef *completeClass(scopedNameDef *snd, optFlags *of, int has_def);
static memberDef *instantiateTemplateMethods(memberDef *tmd, moduleDef *mod);
static void instantiateTemplateEnums(sipSpec *pt, classTmplDef *tcd,
        templateDef *td, classDef *cd, ifaceFileList **used,
        scopedNameDef *type_names, scopedNameDef *type_values);
static void instantiateTemplateVars(sipSpec *pt, classTmplDef *tcd,
        templateDef *td, classDef *cd, ifaceFileList **used,
        scopedNameDef *type_names, scopedNameDef *type_values);
static void instantiateTemplateTypedefs(sipSpec *pt, classTmplDef *tcd,
        templateDef *td, classDef *cd, scopedNameDef *type_names,
        scopedNameDef *type_values);
static overDef *instantiateTemplateOverloads(sipSpec *pt, overDef *tod,
        memberDef *tmethods, memberDef *methods, classTmplDef *tcd,
        templateDef *td, classDef *cd, ifaceFileList **used,
        scopedNameDef *type_names, scopedNameDef *type_values);
static void resolveAnyTypedef(sipSpec *pt, argDef *ad);
static void addTypedef(sipSpec *pt, typedefDef *tdd);
static void addVariable(sipSpec *pt, varDef *vd);
static void applyTypeFlags(moduleDef *mod, argDef *ad, optFlags *flags);
static Format convertFormat(const char *format);
static Signature convertSignature(const char *signature);
static argType convertEncoding(const char *encoding);
static apiVersionRangeDef *getAPIRange(optFlags *optflgs);
static apiVersionRangeDef *convertAPIRange(moduleDef *mod, nameDef *name,
        int from, int to);
static char *convertFeaturedString(char *fs);
static scopedNameDef *text2scopePart(char *text);
static KwArgs keywordArgs(moduleDef *mod, optFlags *optflgs, signatureDef *sd,
        int need_name);
static char *strip(char *s);
static int isEnabledFeature(const char *name);
static void addProperty(sipSpec *pt, moduleDef *mod, classDef *cd,
        const char *name, const char *get, const char *set,
        docstringDef *docstring);
static moduleDef *configureModule(sipSpec *pt, moduleDef *module,
        const char *filename, const char *name, int c_module, KwArgs kwargs,
        int use_arg_names, int use_limited_api, int call_super_init,
        int all_raise_py_exc, const char *def_error_handler,
        docstringDef *docstring);
static void addAutoPyName(moduleDef *mod, const char *remove_leading);
static KwArgs convertKwArgs(const char *kwargs);
static void checkAnnos(optFlags *annos, const char *valid[]);
static void checkNoAnnos(optFlags *annos, const char *msg);
static void appendCodeBlock(codeBlockList **headp, codeBlock *cb);
static void handleKeepReference(optFlags *optflgs, argDef *ad, moduleDef *mod);
static void mappedTypeAnnos(mappedTypeDef *mtd, optFlags *optflgs);
static void add_new_deref(argDef *new, argDef *orig, int isconst);
static void add_derefs(argDef *dst, argDef *src);
static int isBackstop(qualDef *qd);
static void checkEllipsis(signatureDef *sd);
static scopedNameDef *fullyQualifiedName(scopedNameDef *snd);

#line 255 "sipgen\\parser.c"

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

#include "parser.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_TK_API = 3,                     /* TK_API  */
  YYSYMBOL_TK_AUTOPYNAME = 4,              /* TK_AUTOPYNAME  */
  YYSYMBOL_TK_DEFDOCSTRFMT = 5,            /* TK_DEFDOCSTRFMT  */
  YYSYMBOL_TK_DEFDOCSTRSIG = 6,            /* TK_DEFDOCSTRSIG  */
  YYSYMBOL_TK_DEFENCODING = 7,             /* TK_DEFENCODING  */
  YYSYMBOL_TK_PLUGIN = 8,                  /* TK_PLUGIN  */
  YYSYMBOL_TK_VIRTERRORHANDLER = 9,        /* TK_VIRTERRORHANDLER  */
  YYSYMBOL_TK_EXPTYPEHINTCODE = 10,        /* TK_EXPTYPEHINTCODE  */
  YYSYMBOL_TK_TYPEHINTCODE = 11,           /* TK_TYPEHINTCODE  */
  YYSYMBOL_TK_DOCSTRING = 12,              /* TK_DOCSTRING  */
  YYSYMBOL_TK_DOC = 13,                    /* TK_DOC  */
  YYSYMBOL_TK_EXPORTEDDOC = 14,            /* TK_EXPORTEDDOC  */
  YYSYMBOL_TK_EXTRACT = 15,                /* TK_EXTRACT  */
  YYSYMBOL_TK_MAKEFILE = 16,               /* TK_MAKEFILE  */
  YYSYMBOL_TK_ACCESSCODE = 17,             /* TK_ACCESSCODE  */
  YYSYMBOL_TK_GETCODE = 18,                /* TK_GETCODE  */
  YYSYMBOL_TK_SETCODE = 19,                /* TK_SETCODE  */
  YYSYMBOL_TK_PREINITCODE = 20,            /* TK_PREINITCODE  */
  YYSYMBOL_TK_INITCODE = 21,               /* TK_INITCODE  */
  YYSYMBOL_TK_POSTINITCODE = 22,           /* TK_POSTINITCODE  */
  YYSYMBOL_TK_FINALCODE = 23,              /* TK_FINALCODE  */
  YYSYMBOL_TK_UNITCODE = 24,               /* TK_UNITCODE  */
  YYSYMBOL_TK_UNITPOSTINCLUDECODE = 25,    /* TK_UNITPOSTINCLUDECODE  */
  YYSYMBOL_TK_MODCODE = 26,                /* TK_MODCODE  */
  YYSYMBOL_TK_TYPECODE = 27,               /* TK_TYPECODE  */
  YYSYMBOL_TK_PREPYCODE = 28,              /* TK_PREPYCODE  */
  YYSYMBOL_TK_COPYING = 29,                /* TK_COPYING  */
  YYSYMBOL_TK_MAPPEDTYPE = 30,             /* TK_MAPPEDTYPE  */
  YYSYMBOL_TK_CODELINE = 31,               /* TK_CODELINE  */
  YYSYMBOL_TK_IF = 32,                     /* TK_IF  */
  YYSYMBOL_TK_END = 33,                    /* TK_END  */
  YYSYMBOL_TK_NAME_VALUE = 34,             /* TK_NAME_VALUE  */
  YYSYMBOL_TK_PATH_VALUE = 35,             /* TK_PATH_VALUE  */
  YYSYMBOL_TK_STRING_VALUE = 36,           /* TK_STRING_VALUE  */
  YYSYMBOL_TK_VIRTUALCATCHERCODE = 37,     /* TK_VIRTUALCATCHERCODE  */
  YYSYMBOL_TK_TRAVERSECODE = 38,           /* TK_TRAVERSECODE  */
  YYSYMBOL_TK_CLEARCODE = 39,              /* TK_CLEARCODE  */
  YYSYMBOL_TK_GETBUFFERCODE = 40,          /* TK_GETBUFFERCODE  */
  YYSYMBOL_TK_RELEASEBUFFERCODE = 41,      /* TK_RELEASEBUFFERCODE  */
  YYSYMBOL_TK_READBUFFERCODE = 42,         /* TK_READBUFFERCODE  */
  YYSYMBOL_TK_WRITEBUFFERCODE = 43,        /* TK_WRITEBUFFERCODE  */
  YYSYMBOL_TK_SEGCOUNTCODE = 44,           /* TK_SEGCOUNTCODE  */
  YYSYMBOL_TK_CHARBUFFERCODE = 45,         /* TK_CHARBUFFERCODE  */
  YYSYMBOL_TK_PICKLECODE = 46,             /* TK_PICKLECODE  */
  YYSYMBOL_TK_VIRTUALCALLCODE = 47,        /* TK_VIRTUALCALLCODE  */
  YYSYMBOL_TK_METHODCODE = 48,             /* TK_METHODCODE  */
  YYSYMBOL_TK_PREMETHODCODE = 49,          /* TK_PREMETHODCODE  */
  YYSYMBOL_TK_INSTANCECODE = 50,           /* TK_INSTANCECODE  */
  YYSYMBOL_TK_FROMTYPE = 51,               /* TK_FROMTYPE  */
  YYSYMBOL_TK_TOTYPE = 52,                 /* TK_TOTYPE  */
  YYSYMBOL_TK_TOSUBCLASS = 53,             /* TK_TOSUBCLASS  */
  YYSYMBOL_TK_INCLUDE = 54,                /* TK_INCLUDE  */
  YYSYMBOL_TK_OPTINCLUDE = 55,             /* TK_OPTINCLUDE  */
  YYSYMBOL_TK_IMPORT = 56,                 /* TK_IMPORT  */
  YYSYMBOL_TK_EXPHEADERCODE = 57,          /* TK_EXPHEADERCODE  */
  YYSYMBOL_TK_MODHEADERCODE = 58,          /* TK_MODHEADERCODE  */
  YYSYMBOL_TK_TYPEHEADERCODE = 59,         /* TK_TYPEHEADERCODE  */
  YYSYMBOL_TK_MODULE = 60,                 /* TK_MODULE  */
  YYSYMBOL_TK_CMODULE = 61,                /* TK_CMODULE  */
  YYSYMBOL_TK_CONSMODULE = 62,             /* TK_CONSMODULE  */
  YYSYMBOL_TK_COMPOMODULE = 63,            /* TK_COMPOMODULE  */
  YYSYMBOL_TK_CLASS = 64,                  /* TK_CLASS  */
  YYSYMBOL_TK_STRUCT = 65,                 /* TK_STRUCT  */
  YYSYMBOL_TK_PUBLIC = 66,                 /* TK_PUBLIC  */
  YYSYMBOL_TK_PROTECTED = 67,              /* TK_PROTECTED  */
  YYSYMBOL_TK_PRIVATE = 68,                /* TK_PRIVATE  */
  YYSYMBOL_TK_SIGNALS = 69,                /* TK_SIGNALS  */
  YYSYMBOL_TK_SIGNAL_METHOD = 70,          /* TK_SIGNAL_METHOD  */
  YYSYMBOL_TK_SLOTS = 71,                  /* TK_SLOTS  */
  YYSYMBOL_TK_SLOT_METHOD = 72,            /* TK_SLOT_METHOD  */
  YYSYMBOL_TK_BOOL = 73,                   /* TK_BOOL  */
  YYSYMBOL_TK_SHORT = 74,                  /* TK_SHORT  */
  YYSYMBOL_TK_INT = 75,                    /* TK_INT  */
  YYSYMBOL_TK_LONG = 76,                   /* TK_LONG  */
  YYSYMBOL_TK_FLOAT = 77,                  /* TK_FLOAT  */
  YYSYMBOL_TK_DOUBLE = 78,                 /* TK_DOUBLE  */
  YYSYMBOL_TK_CHAR = 79,                   /* TK_CHAR  */
  YYSYMBOL_TK_WCHAR_T = 80,                /* TK_WCHAR_T  */
  YYSYMBOL_TK_VOID = 81,                   /* TK_VOID  */
  YYSYMBOL_TK_PYOBJECT = 82,               /* TK_PYOBJECT  */
  YYSYMBOL_TK_PYTUPLE = 83,                /* TK_PYTUPLE  */
  YYSYMBOL_TK_PYLIST = 84,                 /* TK_PYLIST  */
  YYSYMBOL_TK_PYDICT = 85,                 /* TK_PYDICT  */
  YYSYMBOL_TK_PYCALLABLE = 86,             /* TK_PYCALLABLE  */
  YYSYMBOL_TK_PYSLICE = 87,                /* TK_PYSLICE  */
  YYSYMBOL_TK_PYTYPE = 88,                 /* TK_PYTYPE  */
  YYSYMBOL_TK_PYBUFFER = 89,               /* TK_PYBUFFER  */
  YYSYMBOL_TK_VIRTUAL = 90,                /* TK_VIRTUAL  */
  YYSYMBOL_TK_ENUM = 91,                   /* TK_ENUM  */
  YYSYMBOL_TK_SIGNED = 92,                 /* TK_SIGNED  */
  YYSYMBOL_TK_UNSIGNED = 93,               /* TK_UNSIGNED  */
  YYSYMBOL_TK_SCOPE = 94,                  /* TK_SCOPE  */
  YYSYMBOL_TK_LOGICAL_OR = 95,             /* TK_LOGICAL_OR  */
  YYSYMBOL_TK_CONST = 96,                  /* TK_CONST  */
  YYSYMBOL_TK_STATIC = 97,                 /* TK_STATIC  */
  YYSYMBOL_TK_SIPSIGNAL = 98,              /* TK_SIPSIGNAL  */
  YYSYMBOL_TK_SIPSLOT = 99,                /* TK_SIPSLOT  */
  YYSYMBOL_TK_SIPANYSLOT = 100,            /* TK_SIPANYSLOT  */
  YYSYMBOL_TK_SIPRXCON = 101,              /* TK_SIPRXCON  */
  YYSYMBOL_TK_SIPRXDIS = 102,              /* TK_SIPRXDIS  */
  YYSYMBOL_TK_SIPSLOTCON = 103,            /* TK_SIPSLOTCON  */
  YYSYMBOL_TK_SIPSLOTDIS = 104,            /* TK_SIPSLOTDIS  */
  YYSYMBOL_TK_SIPSSIZET = 105,             /* TK_SIPSSIZET  */
  YYSYMBOL_TK_NUMBER_VALUE = 106,          /* TK_NUMBER_VALUE  */
  YYSYMBOL_TK_REAL_VALUE = 107,            /* TK_REAL_VALUE  */
  YYSYMBOL_TK_TYPEDEF = 108,               /* TK_TYPEDEF  */
  YYSYMBOL_TK_NAMESPACE = 109,             /* TK_NAMESPACE  */
  YYSYMBOL_TK_TIMELINE = 110,              /* TK_TIMELINE  */
  YYSYMBOL_TK_PLATFORMS = 111,             /* TK_PLATFORMS  */
  YYSYMBOL_TK_FEATURE = 112,               /* TK_FEATURE  */
  YYSYMBOL_TK_LICENSE = 113,               /* TK_LICENSE  */
  YYSYMBOL_TK_QCHAR_VALUE = 114,           /* TK_QCHAR_VALUE  */
  YYSYMBOL_TK_TRUE_VALUE = 115,            /* TK_TRUE_VALUE  */
  YYSYMBOL_TK_FALSE_VALUE = 116,           /* TK_FALSE_VALUE  */
  YYSYMBOL_TK_NULL_VALUE = 117,            /* TK_NULL_VALUE  */
  YYSYMBOL_TK_OPERATOR = 118,              /* TK_OPERATOR  */
  YYSYMBOL_TK_THROW = 119,                 /* TK_THROW  */
  YYSYMBOL_TK_QOBJECT = 120,               /* TK_QOBJECT  */
  YYSYMBOL_TK_EXCEPTION = 121,             /* TK_EXCEPTION  */
  YYSYMBOL_TK_RAISECODE = 122,             /* TK_RAISECODE  */
  YYSYMBOL_TK_VIRTERRORCODE = 123,         /* TK_VIRTERRORCODE  */
  YYSYMBOL_TK_EXPLICIT = 124,              /* TK_EXPLICIT  */
  YYSYMBOL_TK_TEMPLATE = 125,              /* TK_TEMPLATE  */
  YYSYMBOL_TK_FINAL = 126,                 /* TK_FINAL  */
  YYSYMBOL_TK_ELLIPSIS = 127,              /* TK_ELLIPSIS  */
  YYSYMBOL_TK_DEFMETATYPE = 128,           /* TK_DEFMETATYPE  */
  YYSYMBOL_TK_DEFSUPERTYPE = 129,          /* TK_DEFSUPERTYPE  */
  YYSYMBOL_TK_PROPERTY = 130,              /* TK_PROPERTY  */
  YYSYMBOL_TK_HIDE_NS = 131,               /* TK_HIDE_NS  */
  YYSYMBOL_TK_FORMAT = 132,                /* TK_FORMAT  */
  YYSYMBOL_TK_GET = 133,                   /* TK_GET  */
  YYSYMBOL_TK_ID = 134,                    /* TK_ID  */
  YYSYMBOL_TK_KWARGS = 135,                /* TK_KWARGS  */
  YYSYMBOL_TK_LANGUAGE = 136,              /* TK_LANGUAGE  */
  YYSYMBOL_TK_LICENSEE = 137,              /* TK_LICENSEE  */
  YYSYMBOL_TK_NAME = 138,                  /* TK_NAME  */
  YYSYMBOL_TK_OPTIONAL = 139,              /* TK_OPTIONAL  */
  YYSYMBOL_TK_ORDER = 140,                 /* TK_ORDER  */
  YYSYMBOL_TK_REMOVELEADING = 141,         /* TK_REMOVELEADING  */
  YYSYMBOL_TK_SET = 142,                   /* TK_SET  */
  YYSYMBOL_TK_SIGNATURE = 143,             /* TK_SIGNATURE  */
  YYSYMBOL_TK_TIMESTAMP = 144,             /* TK_TIMESTAMP  */
  YYSYMBOL_TK_TYPE = 145,                  /* TK_TYPE  */
  YYSYMBOL_TK_USEARGNAMES = 146,           /* TK_USEARGNAMES  */
  YYSYMBOL_TK_USELIMITEDAPI = 147,         /* TK_USELIMITEDAPI  */
  YYSYMBOL_TK_ALLRAISEPYEXC = 148,         /* TK_ALLRAISEPYEXC  */
  YYSYMBOL_TK_CALLSUPERINIT = 149,         /* TK_CALLSUPERINIT  */
  YYSYMBOL_TK_DEFERRORHANDLER = 150,       /* TK_DEFERRORHANDLER  */
  YYSYMBOL_TK_VERSION = 151,               /* TK_VERSION  */
  YYSYMBOL_152_ = 152,                     /* '('  */
  YYSYMBOL_153_ = 153,                     /* ')'  */
  YYSYMBOL_154_ = 154,                     /* ','  */
  YYSYMBOL_155_ = 155,                     /* '='  */
  YYSYMBOL_156_ = 156,                     /* '{'  */
  YYSYMBOL_157_ = 157,                     /* '}'  */
  YYSYMBOL_158_ = 158,                     /* ';'  */
  YYSYMBOL_159_ = 159,                     /* '!'  */
  YYSYMBOL_160_ = 160,                     /* '-'  */
  YYSYMBOL_161_ = 161,                     /* '+'  */
  YYSYMBOL_162_ = 162,                     /* '*'  */
  YYSYMBOL_163_ = 163,                     /* '/'  */
  YYSYMBOL_164_ = 164,                     /* '&'  */
  YYSYMBOL_165_ = 165,                     /* '|'  */
  YYSYMBOL_166_ = 166,                     /* '~'  */
  YYSYMBOL_167_ = 167,                     /* '<'  */
  YYSYMBOL_168_ = 168,                     /* '>'  */
  YYSYMBOL_169_ = 169,                     /* ':'  */
  YYSYMBOL_170_ = 170,                     /* '['  */
  YYSYMBOL_171_ = 171,                     /* ']'  */
  YYSYMBOL_172_ = 172,                     /* '%'  */
  YYSYMBOL_173_ = 173,                     /* '^'  */
  YYSYMBOL_YYACCEPT = 174,                 /* $accept  */
  YYSYMBOL_specification = 175,            /* specification  */
  YYSYMBOL_statement = 176,                /* statement  */
  YYSYMBOL_177_1 = 177,                    /* $@1  */
  YYSYMBOL_modstatement = 178,             /* modstatement  */
  YYSYMBOL_nsstatement = 179,              /* nsstatement  */
  YYSYMBOL_defdocstringfmt = 180,          /* defdocstringfmt  */
  YYSYMBOL_defdocstringfmt_args = 181,     /* defdocstringfmt_args  */
  YYSYMBOL_defdocstringfmt_arg_list = 182, /* defdocstringfmt_arg_list  */
  YYSYMBOL_defdocstringfmt_arg = 183,      /* defdocstringfmt_arg  */
  YYSYMBOL_defdocstringsig = 184,          /* defdocstringsig  */
  YYSYMBOL_defdocstringsig_args = 185,     /* defdocstringsig_args  */
  YYSYMBOL_defdocstringsig_arg_list = 186, /* defdocstringsig_arg_list  */
  YYSYMBOL_defdocstringsig_arg = 187,      /* defdocstringsig_arg  */
  YYSYMBOL_defencoding = 188,              /* defencoding  */
  YYSYMBOL_defencoding_args = 189,         /* defencoding_args  */
  YYSYMBOL_defencoding_arg_list = 190,     /* defencoding_arg_list  */
  YYSYMBOL_defencoding_arg = 191,          /* defencoding_arg  */
  YYSYMBOL_plugin = 192,                   /* plugin  */
  YYSYMBOL_plugin_args = 193,              /* plugin_args  */
  YYSYMBOL_plugin_arg_list = 194,          /* plugin_arg_list  */
  YYSYMBOL_plugin_arg = 195,               /* plugin_arg  */
  YYSYMBOL_virterrorhandler = 196,         /* virterrorhandler  */
  YYSYMBOL_veh_args = 197,                 /* veh_args  */
  YYSYMBOL_veh_arg_list = 198,             /* veh_arg_list  */
  YYSYMBOL_veh_arg = 199,                  /* veh_arg  */
  YYSYMBOL_api = 200,                      /* api  */
  YYSYMBOL_api_args = 201,                 /* api_args  */
  YYSYMBOL_api_arg_list = 202,             /* api_arg_list  */
  YYSYMBOL_api_arg = 203,                  /* api_arg  */
  YYSYMBOL_exception = 204,                /* exception  */
  YYSYMBOL_baseexception = 205,            /* baseexception  */
  YYSYMBOL_exception_body = 206,           /* exception_body  */
  YYSYMBOL_exception_body_directives = 207, /* exception_body_directives  */
  YYSYMBOL_exception_body_directive = 208, /* exception_body_directive  */
  YYSYMBOL_raisecode = 209,                /* raisecode  */
  YYSYMBOL_mappedtype = 210,               /* mappedtype  */
  YYSYMBOL_211_2 = 211,                    /* $@2  */
  YYSYMBOL_mappedtypetmpl = 212,           /* mappedtypetmpl  */
  YYSYMBOL_213_3 = 213,                    /* $@3  */
  YYSYMBOL_mtdefinition = 214,             /* mtdefinition  */
  YYSYMBOL_mtbody = 215,                   /* mtbody  */
  YYSYMBOL_mtline = 216,                   /* mtline  */
  YYSYMBOL_mtfunction = 217,               /* mtfunction  */
  YYSYMBOL_namespace = 218,                /* namespace  */
  YYSYMBOL_219_4 = 219,                    /* $@4  */
  YYSYMBOL_optnsbody = 220,                /* optnsbody  */
  YYSYMBOL_nsbody = 221,                   /* nsbody  */
  YYSYMBOL_platforms = 222,                /* platforms  */
  YYSYMBOL_223_5 = 223,                    /* $@5  */
  YYSYMBOL_platformlist = 224,             /* platformlist  */
  YYSYMBOL_platform = 225,                 /* platform  */
  YYSYMBOL_feature = 226,                  /* feature  */
  YYSYMBOL_feature_args = 227,             /* feature_args  */
  YYSYMBOL_feature_arg_list = 228,         /* feature_arg_list  */
  YYSYMBOL_feature_arg = 229,              /* feature_arg  */
  YYSYMBOL_timeline = 230,                 /* timeline  */
  YYSYMBOL_231_6 = 231,                    /* $@6  */
  YYSYMBOL_qualifierlist = 232,            /* qualifierlist  */
  YYSYMBOL_qualifiername = 233,            /* qualifiername  */
  YYSYMBOL_ifstart = 234,                  /* ifstart  */
  YYSYMBOL_235_7 = 235,                    /* $@7  */
  YYSYMBOL_oredqualifiers = 236,           /* oredqualifiers  */
  YYSYMBOL_qualifiers = 237,               /* qualifiers  */
  YYSYMBOL_ifend = 238,                    /* ifend  */
  YYSYMBOL_license = 239,                  /* license  */
  YYSYMBOL_license_args = 240,             /* license_args  */
  YYSYMBOL_license_arg_list = 241,         /* license_arg_list  */
  YYSYMBOL_license_arg = 242,              /* license_arg  */
  YYSYMBOL_defmetatype = 243,              /* defmetatype  */
  YYSYMBOL_defmetatype_args = 244,         /* defmetatype_args  */
  YYSYMBOL_defmetatype_arg_list = 245,     /* defmetatype_arg_list  */
  YYSYMBOL_defmetatype_arg = 246,          /* defmetatype_arg  */
  YYSYMBOL_defsupertype = 247,             /* defsupertype  */
  YYSYMBOL_defsupertype_args = 248,        /* defsupertype_args  */
  YYSYMBOL_defsupertype_arg_list = 249,    /* defsupertype_arg_list  */
  YYSYMBOL_defsupertype_arg = 250,         /* defsupertype_arg  */
  YYSYMBOL_hiddenns = 251,                 /* hiddenns  */
  YYSYMBOL_hiddenns_args = 252,            /* hiddenns_args  */
  YYSYMBOL_hiddenns_arg_list = 253,        /* hiddenns_arg_list  */
  YYSYMBOL_hiddenns_arg = 254,             /* hiddenns_arg  */
  YYSYMBOL_consmodule = 255,               /* consmodule  */
  YYSYMBOL_consmodule_args = 256,          /* consmodule_args  */
  YYSYMBOL_consmodule_arg_list = 257,      /* consmodule_arg_list  */
  YYSYMBOL_consmodule_arg = 258,           /* consmodule_arg  */
  YYSYMBOL_consmodule_body = 259,          /* consmodule_body  */
  YYSYMBOL_consmodule_body_directives = 260, /* consmodule_body_directives  */
  YYSYMBOL_consmodule_body_directive = 261, /* consmodule_body_directive  */
  YYSYMBOL_compmodule = 262,               /* compmodule  */
  YYSYMBOL_compmodule_args = 263,          /* compmodule_args  */
  YYSYMBOL_compmodule_arg_list = 264,      /* compmodule_arg_list  */
  YYSYMBOL_compmodule_arg = 265,           /* compmodule_arg  */
  YYSYMBOL_compmodule_body = 266,          /* compmodule_body  */
  YYSYMBOL_compmodule_body_directives = 267, /* compmodule_body_directives  */
  YYSYMBOL_compmodule_body_directive = 268, /* compmodule_body_directive  */
  YYSYMBOL_module = 269,                   /* module  */
  YYSYMBOL_module_args = 270,              /* module_args  */
  YYSYMBOL_271_8 = 271,                    /* $@8  */
  YYSYMBOL_module_arg_list = 272,          /* module_arg_list  */
  YYSYMBOL_module_arg = 273,               /* module_arg  */
  YYSYMBOL_module_body = 274,              /* module_body  */
  YYSYMBOL_module_body_directives = 275,   /* module_body_directives  */
  YYSYMBOL_module_body_directive = 276,    /* module_body_directive  */
  YYSYMBOL_dottedname = 277,               /* dottedname  */
  YYSYMBOL_optnumber = 278,                /* optnumber  */
  YYSYMBOL_include = 279,                  /* include  */
  YYSYMBOL_include_args = 280,             /* include_args  */
  YYSYMBOL_include_arg_list = 281,         /* include_arg_list  */
  YYSYMBOL_include_arg = 282,              /* include_arg  */
  YYSYMBOL_optinclude = 283,               /* optinclude  */
  YYSYMBOL_import = 284,                   /* import  */
  YYSYMBOL_import_args = 285,              /* import_args  */
  YYSYMBOL_import_arg_list = 286,          /* import_arg_list  */
  YYSYMBOL_import_arg = 287,               /* import_arg  */
  YYSYMBOL_optaccesscode = 288,            /* optaccesscode  */
  YYSYMBOL_optgetcode = 289,               /* optgetcode  */
  YYSYMBOL_optsetcode = 290,               /* optsetcode  */
  YYSYMBOL_copying = 291,                  /* copying  */
  YYSYMBOL_exphdrcode = 292,               /* exphdrcode  */
  YYSYMBOL_modhdrcode = 293,               /* modhdrcode  */
  YYSYMBOL_typehdrcode = 294,              /* typehdrcode  */
  YYSYMBOL_travcode = 295,                 /* travcode  */
  YYSYMBOL_clearcode = 296,                /* clearcode  */
  YYSYMBOL_getbufcode = 297,               /* getbufcode  */
  YYSYMBOL_releasebufcode = 298,           /* releasebufcode  */
  YYSYMBOL_readbufcode = 299,              /* readbufcode  */
  YYSYMBOL_writebufcode = 300,             /* writebufcode  */
  YYSYMBOL_segcountcode = 301,             /* segcountcode  */
  YYSYMBOL_charbufcode = 302,              /* charbufcode  */
  YYSYMBOL_instancecode = 303,             /* instancecode  */
  YYSYMBOL_picklecode = 304,               /* picklecode  */
  YYSYMBOL_finalcode = 305,                /* finalcode  */
  YYSYMBOL_modcode = 306,                  /* modcode  */
  YYSYMBOL_typecode = 307,                 /* typecode  */
  YYSYMBOL_preinitcode = 308,              /* preinitcode  */
  YYSYMBOL_initcode = 309,                 /* initcode  */
  YYSYMBOL_postinitcode = 310,             /* postinitcode  */
  YYSYMBOL_unitcode = 311,                 /* unitcode  */
  YYSYMBOL_unitpostinccode = 312,          /* unitpostinccode  */
  YYSYMBOL_prepycode = 313,                /* prepycode  */
  YYSYMBOL_exptypehintcode = 314,          /* exptypehintcode  */
  YYSYMBOL_modtypehintcode = 315,          /* modtypehintcode  */
  YYSYMBOL_classtypehintcode = 316,        /* classtypehintcode  */
  YYSYMBOL_doc = 317,                      /* doc  */
  YYSYMBOL_exporteddoc = 318,              /* exporteddoc  */
  YYSYMBOL_autopyname = 319,               /* autopyname  */
  YYSYMBOL_autopyname_args = 320,          /* autopyname_args  */
  YYSYMBOL_autopyname_arg_list = 321,      /* autopyname_arg_list  */
  YYSYMBOL_autopyname_arg = 322,           /* autopyname_arg  */
  YYSYMBOL_docstring = 323,                /* docstring  */
  YYSYMBOL_docstring_args = 324,           /* docstring_args  */
  YYSYMBOL_docstring_arg_list = 325,       /* docstring_arg_list  */
  YYSYMBOL_docstring_arg = 326,            /* docstring_arg  */
  YYSYMBOL_optdocstring = 327,             /* optdocstring  */
  YYSYMBOL_extract = 328,                  /* extract  */
  YYSYMBOL_extract_args = 329,             /* extract_args  */
  YYSYMBOL_extract_arg_list = 330,         /* extract_arg_list  */
  YYSYMBOL_extract_arg = 331,              /* extract_arg  */
  YYSYMBOL_makefile = 332,                 /* makefile  */
  YYSYMBOL_codeblock = 333,                /* codeblock  */
  YYSYMBOL_codelines = 334,                /* codelines  */
  YYSYMBOL_enum = 335,                     /* enum  */
  YYSYMBOL_336_9 = 336,                    /* $@9  */
  YYSYMBOL_optenumkey = 337,               /* optenumkey  */
  YYSYMBOL_optfilename = 338,              /* optfilename  */
  YYSYMBOL_optname = 339,                  /* optname  */
  YYSYMBOL_optenumbody = 340,              /* optenumbody  */
  YYSYMBOL_enumbody = 341,                 /* enumbody  */
  YYSYMBOL_enumline = 342,                 /* enumline  */
  YYSYMBOL_optcomma = 343,                 /* optcomma  */
  YYSYMBOL_optenumassign = 344,            /* optenumassign  */
  YYSYMBOL_optassign = 345,                /* optassign  */
  YYSYMBOL_expr = 346,                     /* expr  */
  YYSYMBOL_binop = 347,                    /* binop  */
  YYSYMBOL_optunop = 348,                  /* optunop  */
  YYSYMBOL_value = 349,                    /* value  */
  YYSYMBOL_optcast = 350,                  /* optcast  */
  YYSYMBOL_scopedname = 351,               /* scopedname  */
  YYSYMBOL_scopednamehead = 352,           /* scopednamehead  */
  YYSYMBOL_scopepart = 353,                /* scopepart  */
  YYSYMBOL_bool_value = 354,               /* bool_value  */
  YYSYMBOL_simplevalue = 355,              /* simplevalue  */
  YYSYMBOL_exprlist = 356,                 /* exprlist  */
  YYSYMBOL_typedef = 357,                  /* typedef  */
  YYSYMBOL_struct = 358,                   /* struct  */
  YYSYMBOL_359_10 = 359,                   /* $@10  */
  YYSYMBOL_360_11 = 360,                   /* $@11  */
  YYSYMBOL_classtmpl = 361,                /* classtmpl  */
  YYSYMBOL_362_12 = 362,                   /* $@12  */
  YYSYMBOL_template = 363,                 /* template  */
  YYSYMBOL_class = 364,                    /* class  */
  YYSYMBOL_365_13 = 365,                   /* $@13  */
  YYSYMBOL_366_14 = 366,                   /* $@14  */
  YYSYMBOL_superclasses = 367,             /* superclasses  */
  YYSYMBOL_superlist = 368,                /* superlist  */
  YYSYMBOL_superclass = 369,               /* superclass  */
  YYSYMBOL_class_access = 370,             /* class_access  */
  YYSYMBOL_optclassbody = 371,             /* optclassbody  */
  YYSYMBOL_classbody = 372,                /* classbody  */
  YYSYMBOL_classline = 373,                /* classline  */
  YYSYMBOL_property = 374,                 /* property  */
  YYSYMBOL_property_args = 375,            /* property_args  */
  YYSYMBOL_property_arg_list = 376,        /* property_arg_list  */
  YYSYMBOL_property_arg = 377,             /* property_arg  */
  YYSYMBOL_property_body = 378,            /* property_body  */
  YYSYMBOL_property_body_directives = 379, /* property_body_directives  */
  YYSYMBOL_property_body_directive = 380,  /* property_body_directive  */
  YYSYMBOL_name_or_string = 381,           /* name_or_string  */
  YYSYMBOL_optslot = 382,                  /* optslot  */
  YYSYMBOL_dtor = 383,                     /* dtor  */
  YYSYMBOL_ctor = 384,                     /* ctor  */
  YYSYMBOL_385_15 = 385,                   /* $@15  */
  YYSYMBOL_simplector = 386,               /* simplector  */
  YYSYMBOL_optctorsig = 387,               /* optctorsig  */
  YYSYMBOL_388_16 = 388,                   /* $@16  */
  YYSYMBOL_optsig = 389,                   /* optsig  */
  YYSYMBOL_390_17 = 390,                   /* $@17  */
  YYSYMBOL_optvirtual = 391,               /* optvirtual  */
  YYSYMBOL_function = 392,                 /* function  */
  YYSYMBOL_operatorname = 393,             /* operatorname  */
  YYSYMBOL_optconst = 394,                 /* optconst  */
  YYSYMBOL_optfinal = 395,                 /* optfinal  */
  YYSYMBOL_optabstract = 396,              /* optabstract  */
  YYSYMBOL_optflags = 397,                 /* optflags  */
  YYSYMBOL_flaglist = 398,                 /* flaglist  */
  YYSYMBOL_flag = 399,                     /* flag  */
  YYSYMBOL_flagvalue = 400,                /* flagvalue  */
  YYSYMBOL_virtualcallcode = 401,          /* virtualcallcode  */
  YYSYMBOL_methodcode = 402,               /* methodcode  */
  YYSYMBOL_premethodcode = 403,            /* premethodcode  */
  YYSYMBOL_virtualcatchercode = 404,       /* virtualcatchercode  */
  YYSYMBOL_arglist = 405,                  /* arglist  */
  YYSYMBOL_rawarglist = 406,               /* rawarglist  */
  YYSYMBOL_argvalue = 407,                 /* argvalue  */
  YYSYMBOL_varmember = 408,                /* varmember  */
  YYSYMBOL_409_18 = 409,                   /* $@18  */
  YYSYMBOL_410_19 = 410,                   /* $@19  */
  YYSYMBOL_simple_varmem = 411,            /* simple_varmem  */
  YYSYMBOL_412_20 = 412,                   /* $@20  */
  YYSYMBOL_varmem = 413,                   /* varmem  */
  YYSYMBOL_member = 414,                   /* member  */
  YYSYMBOL_415_21 = 415,                   /* $@21  */
  YYSYMBOL_variable = 416,                 /* variable  */
  YYSYMBOL_variable_body = 417,            /* variable_body  */
  YYSYMBOL_variable_body_directives = 418, /* variable_body_directives  */
  YYSYMBOL_variable_body_directive = 419,  /* variable_body_directive  */
  YYSYMBOL_cpptype = 420,                  /* cpptype  */
  YYSYMBOL_argtype = 421,                  /* argtype  */
  YYSYMBOL_optref = 422,                   /* optref  */
  YYSYMBOL_deref = 423,                    /* deref  */
  YYSYMBOL_basetype = 424,                 /* basetype  */
  YYSYMBOL_cpptypelist = 425,              /* cpptypelist  */
  YYSYMBOL_optexceptions = 426,            /* optexceptions  */
  YYSYMBOL_exceptionlist = 427             /* exceptionlist  */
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
typedef yytype_int16 yy_state_t;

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
#define YYLAST   1611

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  174
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  254
/* YYNRULES -- Number of rules.  */
#define YYNRULES  594
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1042

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   406


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   159,     2,     2,     2,   172,   164,     2,
     152,   153,   162,   161,   154,   160,     2,   163,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   169,   158,
     167,   155,   168,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   170,     2,   171,   173,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   156,   165,   157,   166,     2,     2,     2,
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
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   576,   576,   577,   580,   580,   599,   600,   601,   602,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   629,   630,   631,   632,
     633,   634,   635,   636,   639,   640,   641,   642,   643,   644,
     645,   646,   647,   648,   649,   650,   663,   669,   674,   679,
     680,   690,   697,   703,   708,   713,   714,   724,   731,   740,
     745,   750,   751,   761,   768,   779,   784,   789,   790,   800,
     807,   836,   841,   846,   847,   857,   864,   890,   898,   903,
     904,   915,   921,   929,   976,   980,  1087,  1092,  1093,  1104,
    1107,  1110,  1124,  1140,  1145,  1145,  1168,  1168,  1235,  1249,
    1250,  1253,  1254,  1255,  1259,  1263,  1272,  1281,  1290,  1291,
    1294,  1309,  1309,  1346,  1347,  1350,  1351,  1354,  1354,  1383,
    1384,  1387,  1393,  1399,  1404,  1409,  1410,  1420,  1427,  1427,
    1453,  1454,  1457,  1463,  1463,  1482,  1485,  1488,  1491,  1496,
    1497,  1502,  1510,  1547,  1555,  1561,  1566,  1567,  1580,  1588,
    1596,  1604,  1614,  1625,  1630,  1635,  1636,  1646,  1653,  1664,
    1669,  1674,  1675,  1685,  1692,  1704,  1709,  1714,  1715,  1725,
    1732,  1752,  1757,  1762,  1763,  1773,  1780,  1784,  1789,  1790,
    1800,  1803,  1806,  1820,  1838,  1843,  1848,  1849,  1859,  1866,
    1870,  1875,  1876,  1886,  1889,  1892,  1906,  1917,  1927,  1927,
    1940,  1945,  1946,  1963,  1975,  1993,  2005,  2017,  2029,  2041,
    2053,  2065,  2084,  2088,  2093,  2094,  2104,  2107,  2110,  2113,
    2127,  2128,  2144,  2147,  2150,  2159,  2165,  2170,  2171,  2182,
    2188,  2196,  2204,  2210,  2215,  2220,  2221,  2231,  2238,  2241,
    2246,  2249,  2254,  2257,  2262,  2268,  2274,  2280,  2285,  2290,
    2295,  2300,  2305,  2310,  2315,  2320,  2325,  2330,  2335,  2340,
    2346,  2351,  2357,  2363,  2369,  2375,  2381,  2386,  2392,  2398,
    2403,  2409,  2415,  2421,  2426,  2427,  2437,  2444,  2528,  2532,
    2538,  2543,  2544,  2555,  2561,  2569,  2572,  2575,  2584,  2590,
    2595,  2596,  2607,  2613,  2624,  2629,  2632,  2633,  2643,  2643,
    2667,  2670,  2673,  2678,  2681,  2686,  2689,  2694,  2695,  2698,
    2699,  2702,  2703,  2704,  2743,  2744,  2747,  2748,  2751,  2754,
    2759,  2760,  2778,  2781,  2784,  2787,  2790,  2793,  2798,  2801,
    2804,  2807,  2810,  2813,  2816,  2821,  2836,  2839,  2844,  2850,
    2853,  2854,  2862,  2867,  2870,  2875,  2884,  2894,  2898,  2902,
    2906,  2910,  2914,  2920,  2925,  2931,  2949,  2971,  3010,  3016,
    3010,  3059,  3059,  3085,  3090,  3096,  3090,  3135,  3136,  3139,
    3140,  3143,  3195,  3198,  3201,  3204,  3209,  3212,  3217,  3218,
    3219,  3222,  3223,  3224,  3225,  3226,  3227,  3228,  3229,  3230,
    3231,  3232,  3243,  3247,  3251,  3262,  3273,  3284,  3295,  3306,
    3317,  3328,  3339,  3350,  3361,  3372,  3383,  3384,  3385,  3386,
    3397,  3408,  3419,  3426,  3433,  3440,  3449,  3462,  3467,  3468,
    3480,  3487,  3494,  3503,  3507,  3512,  3513,  3523,  3526,  3529,
    3543,  3544,  3547,  3550,  3555,  3619,  3619,  3620,  3623,  3669,
    3672,  3672,  3683,  3686,  3686,  3698,  3701,  3706,  3724,  3744,
    3788,  3869,  3870,  3871,  3872,  3873,  3874,  3875,  3876,  3877,
    3878,  3879,  3880,  3881,  3882,  3883,  3884,  3885,  3886,  3887,
    3888,  3889,  3890,  3891,  3892,  3893,  3894,  3895,  3896,  3897,
    3900,  3903,  3908,  3911,  3916,  3919,  3927,  3930,  3936,  3940,
    3952,  3956,  3962,  3966,  3989,  3993,  3999,  4002,  4007,  4010,
    4015,  4018,  4023,  4026,  4031,  4083,  4088,  4094,  4117,  4129,
    4141,  4153,  4172,  4183,  4200,  4217,  4226,  4233,  4233,  4234,
    4234,  4235,  4239,  4239,  4240,  4244,  4245,  4249,  4249,  4250,
    4253,  4308,  4314,  4319,  4320,  4332,  4335,  4338,  4353,  4368,
    4385,  4390,  4404,  4507,  4510,  4518,  4521,  4524,  4529,  4537,
    4548,  4563,  4567,  4571,  4575,  4579,  4583,  4587,  4591,  4595,
    4599,  4603,  4607,  4611,  4615,  4619,  4623,  4627,  4631,  4635,
    4639,  4643,  4647,  4651,  4655,  4659,  4663,  4667,  4673,  4679,
    4695,  4698,  4706,  4712,  4719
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
  "\"end of file\"", "error", "\"invalid token\"", "TK_API",
  "TK_AUTOPYNAME", "TK_DEFDOCSTRFMT", "TK_DEFDOCSTRSIG", "TK_DEFENCODING",
  "TK_PLUGIN", "TK_VIRTERRORHANDLER", "TK_EXPTYPEHINTCODE",
  "TK_TYPEHINTCODE", "TK_DOCSTRING", "TK_DOC", "TK_EXPORTEDDOC",
  "TK_EXTRACT", "TK_MAKEFILE", "TK_ACCESSCODE", "TK_GETCODE", "TK_SETCODE",
  "TK_PREINITCODE", "TK_INITCODE", "TK_POSTINITCODE", "TK_FINALCODE",
  "TK_UNITCODE", "TK_UNITPOSTINCLUDECODE", "TK_MODCODE", "TK_TYPECODE",
  "TK_PREPYCODE", "TK_COPYING", "TK_MAPPEDTYPE", "TK_CODELINE", "TK_IF",
  "TK_END", "TK_NAME_VALUE", "TK_PATH_VALUE", "TK_STRING_VALUE",
  "TK_VIRTUALCATCHERCODE", "TK_TRAVERSECODE", "TK_CLEARCODE",
  "TK_GETBUFFERCODE", "TK_RELEASEBUFFERCODE", "TK_READBUFFERCODE",
  "TK_WRITEBUFFERCODE", "TK_SEGCOUNTCODE", "TK_CHARBUFFERCODE",
  "TK_PICKLECODE", "TK_VIRTUALCALLCODE", "TK_METHODCODE",
  "TK_PREMETHODCODE", "TK_INSTANCECODE", "TK_FROMTYPE", "TK_TOTYPE",
  "TK_TOSUBCLASS", "TK_INCLUDE", "TK_OPTINCLUDE", "TK_IMPORT",
  "TK_EXPHEADERCODE", "TK_MODHEADERCODE", "TK_TYPEHEADERCODE", "TK_MODULE",
  "TK_CMODULE", "TK_CONSMODULE", "TK_COMPOMODULE", "TK_CLASS", "TK_STRUCT",
  "TK_PUBLIC", "TK_PROTECTED", "TK_PRIVATE", "TK_SIGNALS",
  "TK_SIGNAL_METHOD", "TK_SLOTS", "TK_SLOT_METHOD", "TK_BOOL", "TK_SHORT",
  "TK_INT", "TK_LONG", "TK_FLOAT", "TK_DOUBLE", "TK_CHAR", "TK_WCHAR_T",
  "TK_VOID", "TK_PYOBJECT", "TK_PYTUPLE", "TK_PYLIST", "TK_PYDICT",
  "TK_PYCALLABLE", "TK_PYSLICE", "TK_PYTYPE", "TK_PYBUFFER", "TK_VIRTUAL",
  "TK_ENUM", "TK_SIGNED", "TK_UNSIGNED", "TK_SCOPE", "TK_LOGICAL_OR",
  "TK_CONST", "TK_STATIC", "TK_SIPSIGNAL", "TK_SIPSLOT", "TK_SIPANYSLOT",
  "TK_SIPRXCON", "TK_SIPRXDIS", "TK_SIPSLOTCON", "TK_SIPSLOTDIS",
  "TK_SIPSSIZET", "TK_NUMBER_VALUE", "TK_REAL_VALUE", "TK_TYPEDEF",
  "TK_NAMESPACE", "TK_TIMELINE", "TK_PLATFORMS", "TK_FEATURE",
  "TK_LICENSE", "TK_QCHAR_VALUE", "TK_TRUE_VALUE", "TK_FALSE_VALUE",
  "TK_NULL_VALUE", "TK_OPERATOR", "TK_THROW", "TK_QOBJECT", "TK_EXCEPTION",
  "TK_RAISECODE", "TK_VIRTERRORCODE", "TK_EXPLICIT", "TK_TEMPLATE",
  "TK_FINAL", "TK_ELLIPSIS", "TK_DEFMETATYPE", "TK_DEFSUPERTYPE",
  "TK_PROPERTY", "TK_HIDE_NS", "TK_FORMAT", "TK_GET", "TK_ID", "TK_KWARGS",
  "TK_LANGUAGE", "TK_LICENSEE", "TK_NAME", "TK_OPTIONAL", "TK_ORDER",
  "TK_REMOVELEADING", "TK_SET", "TK_SIGNATURE", "TK_TIMESTAMP", "TK_TYPE",
  "TK_USEARGNAMES", "TK_USELIMITEDAPI", "TK_ALLRAISEPYEXC",
  "TK_CALLSUPERINIT", "TK_DEFERRORHANDLER", "TK_VERSION", "'('", "')'",
  "','", "'='", "'{'", "'}'", "';'", "'!'", "'-'", "'+'", "'*'", "'/'",
  "'&'", "'|'", "'~'", "'<'", "'>'", "':'", "'['", "']'", "'%'", "'^'",
  "$accept", "specification", "statement", "$@1", "modstatement",
  "nsstatement", "defdocstringfmt", "defdocstringfmt_args",
  "defdocstringfmt_arg_list", "defdocstringfmt_arg", "defdocstringsig",
  "defdocstringsig_args", "defdocstringsig_arg_list",
  "defdocstringsig_arg", "defencoding", "defencoding_args",
  "defencoding_arg_list", "defencoding_arg", "plugin", "plugin_args",
  "plugin_arg_list", "plugin_arg", "virterrorhandler", "veh_args",
  "veh_arg_list", "veh_arg", "api", "api_args", "api_arg_list", "api_arg",
  "exception", "baseexception", "exception_body",
  "exception_body_directives", "exception_body_directive", "raisecode",
  "mappedtype", "$@2", "mappedtypetmpl", "$@3", "mtdefinition", "mtbody",
  "mtline", "mtfunction", "namespace", "$@4", "optnsbody", "nsbody",
  "platforms", "$@5", "platformlist", "platform", "feature",
  "feature_args", "feature_arg_list", "feature_arg", "timeline", "$@6",
  "qualifierlist", "qualifiername", "ifstart", "$@7", "oredqualifiers",
  "qualifiers", "ifend", "license", "license_args", "license_arg_list",
  "license_arg", "defmetatype", "defmetatype_args", "defmetatype_arg_list",
  "defmetatype_arg", "defsupertype", "defsupertype_args",
  "defsupertype_arg_list", "defsupertype_arg", "hiddenns", "hiddenns_args",
  "hiddenns_arg_list", "hiddenns_arg", "consmodule", "consmodule_args",
  "consmodule_arg_list", "consmodule_arg", "consmodule_body",
  "consmodule_body_directives", "consmodule_body_directive", "compmodule",
  "compmodule_args", "compmodule_arg_list", "compmodule_arg",
  "compmodule_body", "compmodule_body_directives",
  "compmodule_body_directive", "module", "module_args", "$@8",
  "module_arg_list", "module_arg", "module_body", "module_body_directives",
  "module_body_directive", "dottedname", "optnumber", "include",
  "include_args", "include_arg_list", "include_arg", "optinclude",
  "import", "import_args", "import_arg_list", "import_arg",
  "optaccesscode", "optgetcode", "optsetcode", "copying", "exphdrcode",
  "modhdrcode", "typehdrcode", "travcode", "clearcode", "getbufcode",
  "releasebufcode", "readbufcode", "writebufcode", "segcountcode",
  "charbufcode", "instancecode", "picklecode", "finalcode", "modcode",
  "typecode", "preinitcode", "initcode", "postinitcode", "unitcode",
  "unitpostinccode", "prepycode", "exptypehintcode", "modtypehintcode",
  "classtypehintcode", "doc", "exporteddoc", "autopyname",
  "autopyname_args", "autopyname_arg_list", "autopyname_arg", "docstring",
  "docstring_args", "docstring_arg_list", "docstring_arg", "optdocstring",
  "extract", "extract_args", "extract_arg_list", "extract_arg", "makefile",
  "codeblock", "codelines", "enum", "$@9", "optenumkey", "optfilename",
  "optname", "optenumbody", "enumbody", "enumline", "optcomma",
  "optenumassign", "optassign", "expr", "binop", "optunop", "value",
  "optcast", "scopedname", "scopednamehead", "scopepart", "bool_value",
  "simplevalue", "exprlist", "typedef", "struct", "$@10", "$@11",
  "classtmpl", "$@12", "template", "class", "$@13", "$@14", "superclasses",
  "superlist", "superclass", "class_access", "optclassbody", "classbody",
  "classline", "property", "property_args", "property_arg_list",
  "property_arg", "property_body", "property_body_directives",
  "property_body_directive", "name_or_string", "optslot", "dtor", "ctor",
  "$@15", "simplector", "optctorsig", "$@16", "optsig", "$@17",
  "optvirtual", "function", "operatorname", "optconst", "optfinal",
  "optabstract", "optflags", "flaglist", "flag", "flagvalue",
  "virtualcallcode", "methodcode", "premethodcode", "virtualcatchercode",
  "arglist", "rawarglist", "argvalue", "varmember", "$@18", "$@19",
  "simple_varmem", "$@20", "varmem", "member", "$@21", "variable",
  "variable_body", "variable_body_directives", "variable_body_directive",
  "cpptype", "argtype", "optref", "deref", "basetype", "cpptypelist",
  "optexceptions", "exceptionlist", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-848)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-561)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -848,   264,  -848,  1011,  -848,  -848,    67,    30,    64,    89,
      68,    70,   240,   240,   240,   240,    74,   246,   240,   240,
     240,   240,   240,   240,   240,   240,   313,   143,  -848,  -848,
      26,   284,    56,   240,   240,   240,    46,   272,    49,    59,
     102,   102,  -848,  -848,  -848,   216,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,   260,
     242,   300,   305,   313,  -848,   495,   339,  -848,  -848,    75,
      92,   495,   102,   186,  -848,    61,    63,    65,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,   210,   286,  -848,  -848,  -848,  -848,   332,
    -848,  -848,  -848,    84,  -848,   279,   -21,  -848,  -848,   270,
    -848,  -848,   281,  -848,  -848,   289,  -848,  -848,   295,  -848,
    -848,   297,   240,  -848,  -848,   176,  -848,  -848,  -848,  -848,
      47,   240,   412,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,   102,   290,  -848,  -848,   190,  -848,  -848,  -848,   320,
    -848,  -848,  -848,  -848,  -848,  -848,   195,   306,  -848,   361,
     362,   355,  -848,   378,   363,  -848,  -848,    22,  -848,  -848,
    -848,   440,  -848,  -848,  -848,   442,  -848,   286,  -848,    86,
    -848,   364,   365,  -848,   384,  -848,  -848,   212,   290,   371,
     372,   495,   388,  -848,  -848,   389,  -848,  -848,   390,  -848,
    -848,   495,   305,   313,   466,   -29,   150,   139,  -848,   379,
     383,   181,  -848,   385,   250,  -848,   386,   268,  -848,   387,
     291,  -848,   391,   296,  -848,   392,   298,  -848,  -848,  -848,
    -848,   393,   394,   301,  -848,  -848,  -848,   240,  -848,   497,
    -848,     2,   396,   398,   303,  -848,   399,   311,  -848,   400,
     401,   403,   404,   406,   407,   408,   410,   430,   316,  -848,
     257,  -848,   361,  -848,  -848,   435,   318,  -848,   247,  -848,
     437,   323,  -848,   247,  -848,   370,   370,  -848,   290,  -848,
     139,   290,   381,   377,   510,   511,   438,   325,  -848,   439,
     441,   444,   448,   328,  -848,  -848,  1253,   102,   290,  -848,
       8,   449,   330,  -848,   450,   333,  -848,   451,   336,  -848,
       9,  -848,   290,  -848,  1253,   411,   454,   141,   453,   455,
     456,   461,   462,   463,   464,  -848,    16,    95,   424,   465,
     468,   445,   513,  -848,  -848,   347,   515,  -848,   -21,   588,
    -848,   270,   589,  -848,   281,   590,  -848,   289,   593,  -848,
     295,   594,  -848,   297,   595,   528,  -848,    47,  -848,   480,
     134,  -848,   481,   476,   604,   544,   487,   482,   606,   376,
    -848,   190,   608,  -848,   320,   609,   610,   272,   376,   376,
     376,   376,   614,   538,  -848,   195,   498,    93,  -848,  -848,
      40,  -848,  -848,  -848,  -848,   272,  -848,   362,  -848,  -848,
      31,  -848,  -848,   272,  -848,   378,  -848,  -848,    35,  -848,
    -848,   358,   290,   290,  -848,  -848,   491,   617,   758,   494,
    -848,    28,  -848,  -848,    43,  -848,   347,  -848,   384,   618,
     619,   620,   621,  -848,   212,   440,   440,   440,   440,   440,
     501,   506,   440,   507,   514,  -848,   440,   512,   517,   509,
     495,  -848,   272,  -848,   388,   272,  -848,   389,   102,  -848,
     390,  -848,  -848,   519,   319,   516,  -848,   495,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,   518,  -848,   520,
    -848,  -848,  -848,  1253,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,    97,   497,  -848,   235,  -848,  -848,    21,
    -848,   440,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,   535,
    -848,  -848,   114,   240,   521,  -848,  -848,  -848,   522,  -848,
    -848,  -848,   523,  -848,  -848,  -848,  -848,   529,  -848,   102,
    -848,  -848,   526,   665,   532,  -848,  1093,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
     290,   290,   290,   290,   290,  1253,  1253,   290,   592,  1253,
     290,   534,  -848,  -848,    83,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,   481,   592,   240,   240,   240,  -848,  -848,
      57,  -848,   672,   537,  -848,  -848,   539,   524,  -848,  -848,
    -848,  -848,  -848,   240,   240,   240,   240,   495,    55,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,   657,  -848,
     540,   340,  -848,   542,   545,   342,  -848,  -848,  -848,  -848,
    -848,   358,  -848,   543,   543,   397,  -848,  -848,   549,  -848,
    -848,   512,   512,   512,  -848,  -848,   550,   551,  -848,  -848,
     576,  -848,  -848,   102,   207,  -848,   199,   240,    53,  -848,
    -848,  -848,  -848,  -848,  -848,   576,  -848,  -848,  -848,  -848,
    -848,   240,   687,   548,   592,   361,  -848,  -848,  -848,  -848,
     673,   552,  -848,  -848,   675,  -848,   535,   676,   677,  -848,
     114,  -848,  1192,   556,   557,   553,  -848,  -848,   559,   397,
    -848,   495,  -848,  -848,  -848,   440,   440,  -848,   598,   565,
    -848,  -848,  -848,  -848,  -848,  -848,   534,  -848,  -848,  -848,
    -848,  -848,  -848,  1314,  -848,   562,  -848,   598,  -848,   240,
     690,  -848,   576,   561,   570,  -848,  -848,  -848,  -848,  -848,
    -848,   240,   240,   571,   240,   240,   240,   240,   240,   240,
     240,   240,   240,   240,   240,   240,   654,   654,   654,   558,
    -848,  -848,   563,  -848,  -848,   578,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,
     877,  -848,  -848,  -848,  -848,  -848,   567,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,   534,   290,   573,  -848,   345,
     290,   290,   582,   580,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,   -17,  -848,  -848,   585,  -848,   580,  -848,   240,  -848,
     598,   361,  1253,  -848,  -848,  1253,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,   569,
     574,   575,  -848,  1370,  1370,  1484,  1427,   694,   140,   583,
    -848,  -848,   706,  -848,   591,  -848,   290,  -848,  -848,   102,
     636,   290,   285,   290,  -848,   580,  -848,   596,   597,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,    88,  -848,   571,  -848,
     599,   600,   602,   348,  -848,   247,  -848,   607,  -848,  -848,
     605,  -848,   350,  -848,   577,   207,   352,   577,   290,   592,
     598,   612,   712,   347,   714,  -848,   140,  -848,  -848,  -848,
      37,  -848,   613,   665,  -848,   102,  -848,   625,  -848,   534,
     626,   577,   598,   290,  -848,  -848,  -848,  -848,   627,  -848,
     598,  -848,  -848,   495,   702,   207,   665,   629,   290,   623,
    -848,   580,   615,   240,   704,   702,   702,   577,  -848,   630,
     290,  1253,  -848,   240,   721,   704,   704,   631,   642,   665,
     637,   643,  -848,   240,   713,   721,   721,   665,  1253,   702,
     702,   628,  -848,   240,  -848,   713,   713,   702,   644,   704,
     704,  -848,  -848,  -848,  -848,   704,   632,  -848,   721,  -848,
    -848,  -848
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       4,     4,     2,     0,     1,     3,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   151,   352,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   572,   562,   565,   566,   570,   571,   575,   576,
     577,   578,   579,   580,   581,   582,   583,   584,   585,   310,
       0,   563,     0,     0,   586,     0,     0,   138,   127,     0,
     153,     0,     0,     0,   587,     0,     0,     0,     5,    43,
      19,    20,    21,     9,    42,    14,    50,    40,    41,    46,
      16,    17,    15,    44,    45,    18,    22,    23,    24,     7,
       8,     6,    11,    12,    13,    10,    25,    26,    55,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    52,   558,   349,   350,    51,    47,    49,   371,
      48,    53,    54,     0,   555,     0,     0,    86,    57,     0,
      56,    63,     0,    62,    69,     0,    68,    75,     0,    74,
      81,     0,     0,   306,   277,     0,   278,   280,   281,   298,
       0,     0,   313,   271,   272,   273,   274,   275,   269,   276,
     254,     0,   496,   143,   235,     0,   234,   241,   243,     0,
     242,   255,   256,   257,   230,   231,     0,   222,   208,   232,
       0,   186,   181,     0,   199,   194,   374,   368,   568,   311,
     312,   315,   573,   561,   564,   567,   574,   348,   555,     0,
     121,     0,     0,   133,     0,   132,   154,     0,   496,     0,
      94,     0,     0,   162,   163,     0,   168,   169,     0,   174,
     175,     0,     0,     0,     0,   496,     0,   553,    87,     0,
       0,     0,    89,     0,     0,    59,     0,     0,    65,     0,
       0,    71,     0,     0,    77,     0,     0,    83,    80,   307,
     305,     0,     0,     0,   300,   297,   314,     0,   560,     0,
     104,   315,     0,     0,     0,   237,     0,     0,   245,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   211,
       0,   206,   232,   233,   207,     0,     0,   183,     0,   180,
       0,     0,   196,     0,   193,   377,   377,   316,   496,   569,
     553,   496,     0,   123,     0,     0,     0,     0,   135,     0,
       0,     0,     0,     0,   156,   152,   515,     0,   496,   588,
       0,     0,     0,   165,     0,     0,   171,     0,     0,   177,
       0,   351,   496,   372,   515,   541,     0,     0,     0,   462,
     461,   463,   464,   466,   467,   481,   484,   488,     0,   465,
     468,     0,   557,   554,   551,     0,     0,    88,     0,     0,
      58,     0,     0,    64,     0,     0,    70,     0,     0,    76,
       0,     0,    82,     0,     0,     0,   299,     0,   304,   500,
       0,   498,     0,   145,     0,   149,     0,     0,     0,     0,
     236,     0,     0,   244,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   210,     0,     0,   288,   226,   227,
       0,   224,   228,   229,   209,     0,   182,     0,   190,   191,
       0,   188,   192,     0,   195,     0,   203,   204,     0,   201,
     205,   382,   496,   496,   308,   550,     0,     0,     0,     0,
     142,     0,   140,   131,     0,   129,     0,   134,     0,     0,
       0,     0,     0,   155,     0,   315,   315,   315,   315,   315,
       0,     0,   315,     0,   514,   516,   315,   328,     0,     0,
       0,   373,     0,   164,     0,     0,   170,     0,     0,   176,
       0,   559,   106,     0,     0,     0,   482,     0,   486,   487,
     472,   471,   473,   474,   476,   477,   485,   469,   489,   470,
     483,   475,   478,   515,   556,   440,   441,    91,    92,    90,
      61,    60,    67,    66,    73,    72,    79,    78,    85,    84,
     302,   303,   301,     0,     0,   497,     0,   105,   146,     0,
     144,   315,   239,   353,   354,   240,   238,   247,   246,   213,
     214,   215,   216,   217,   218,   219,   220,   221,   212,     0,
     282,   289,     0,     0,     0,   225,   185,   184,     0,   189,
     198,   197,     0,   202,   383,   384,   385,   378,   379,     0,
     375,   369,     0,   295,     0,   125,     0,   371,   122,   139,
     141,   128,   130,   137,   136,   159,   160,   161,   158,   157,
     496,   496,   496,   496,   496,   515,   515,   496,   490,     0,
     496,   346,   526,    95,     0,    93,   589,   167,   166,   173,
     172,   179,   178,     0,   490,     0,     0,     0,   545,   546,
       0,   543,   248,     0,   479,   480,     0,   230,   504,   505,
     502,   501,   499,     0,     0,     0,     0,     0,     0,   109,
     119,   111,   112,   113,   117,   114,   118,   147,     0,   150,
       0,     0,   284,     0,     0,     0,   291,   287,   223,   187,
     200,   382,   381,   386,   386,   317,   296,   366,     0,   124,
     126,   328,   328,   328,   521,   522,     0,     0,   525,   491,
     492,   517,   552,     0,   329,   330,   338,     0,     0,    97,
     101,    99,   100,   102,   107,   492,   547,   548,   549,   542,
     544,     0,   250,     0,   490,   232,   270,   266,   115,   116,
       0,     0,   110,   148,     0,   283,     0,     0,     0,   290,
       0,   380,   388,     0,     0,   326,   321,   322,     0,   318,
     319,     0,   518,   519,   520,   315,   315,   493,   590,     0,
     332,   333,   334,   335,   336,   337,   346,   339,   341,   342,
     343,   344,   340,     0,   103,     0,    98,   590,   249,     0,
     252,   458,   492,     0,     0,   108,   286,   285,   293,   294,
     292,     0,     0,   352,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   442,   442,   442,     0,
     527,   529,   537,   532,   445,     0,   397,   393,   391,   392,
     403,   404,   405,   406,   407,   408,   409,   410,   411,   412,
     413,   414,   402,   415,   401,   399,   398,   394,   396,   395,
     455,   389,   400,   417,   416,   447,     0,   539,   418,   531,
     534,   535,   536,   376,   370,   346,   496,     0,   320,     0,
     496,   496,     0,   494,   347,   331,   361,   358,   357,   362,
     360,   355,   359,   345,     0,    96,   494,   251,     0,   540,
     590,   232,   515,   279,   268,   515,   258,   259,   260,   261,
     262,   263,   264,   265,   267,   421,   420,   419,   443,     0,
       0,     0,   425,     0,     0,     0,     0,     0,     0,   433,
     387,   390,     0,   327,   324,   309,   496,   523,   524,   592,
       0,   496,   346,   496,   253,   494,   503,     0,     0,   422,
     423,   424,   537,   528,   530,   538,     0,   533,     0,   446,
       0,     0,     0,     0,   428,     0,   426,     0,   325,   323,
       0,   593,     0,   495,   452,   364,     0,   452,   496,   490,
     590,     0,     0,     0,     0,   427,     0,   437,   438,   439,
       0,   435,     0,   295,   591,     0,   453,     0,   356,   346,
       0,   452,   590,   496,   430,   431,   432,   429,     0,   436,
     590,   367,   594,     0,   510,   365,   295,     0,   496,   449,
     434,   494,     0,     0,   508,   510,   510,   452,   450,     0,
     496,   515,   511,     0,   512,   508,   508,     0,     0,   295,
       0,     0,   509,     0,   506,   512,   512,   295,   515,   510,
     510,     0,   513,     0,   460,   506,   506,   510,     0,   508,
     508,   454,   507,   457,   459,   508,     0,   448,   512,   120,
     451,   444
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -848,  -848,   761,  -848,  -848,  -397,  -848,  -848,  -848,   427,
    -848,  -848,  -848,   426,  -848,  -848,  -848,   425,  -848,  -848,
    -848,   428,  -848,  -848,  -848,   382,  -848,  -848,  -848,   402,
    -640,  -848,  -848,  -848,   106,  -848,  -848,  -848,  -848,  -848,
     182,  -848,   158,  -848,  -606,  -848,  -848,  -848,  -848,  -848,
    -848,   353,  -848,  -848,  -848,   351,  -848,  -848,  -848,   359,
    -266,  -848,  -848,  -848,  -264,  -848,  -848,  -848,   354,  -848,
    -848,  -848,   327,  -848,  -848,  -848,   329,  -848,  -848,  -848,
     322,  -848,  -848,  -848,   421,  -848,  -848,   395,  -848,  -848,
    -848,   380,  -848,  -848,   415,  -848,  -848,  -848,  -848,   405,
    -848,  -848,   409,     3,  -269,  -848,  -848,  -848,   413,  -848,
    -848,  -848,  -848,   417,  -848,  -848,  -848,  -848,  -848,  -848,
    -503,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,  -605,
    -848,  -848,  -848,  -583,  -848,  -848,  -848,  -848,  -848,  -848,
    -848,  -848,  -848,  -848,  -848,  -848,  -848,  -848,    98,  -273,
    -848,  -848,    96,  -726,  -848,  -848,  -848,   432,  -848,   -13,
    -848,  -490,  -848,  -848,  -848,  -233,  -848,  -848,   117,  -848,
    -848,  -240,  -799,  -848,  -848,  -646,  -848,   -27,   765,   633,
    -351,  -848,  -848,  -581,  -579,  -848,  -848,  -572,  -848,   825,
    -215,  -848,  -848,   554,  -848,   187,  -848,   183,  -848,    29,
    -848,  -848,  -848,   -95,  -848,  -848,   -98,  -428,  -290,  -848,
    -848,  -848,   -33,  -848,  -848,  -804,  -848,  -848,    12,  -848,
    -595,  -568,  -812,  -187,  -848,   334,  -848,  -516,  -731,  -743,
    -847,  -340,  -848,   261,  -848,  -848,  -848,  -379,  -848,   -25,
    -848,  -848,    15,  -848,  -848,   239,     0,  -848,   564,   664,
     -10,  -204,  -732,  -848
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,     3,    78,    79,    80,   140,   244,   245,
      81,   143,   247,   248,    82,   146,   250,   251,    83,   149,
     253,   254,    84,   152,   256,   257,    85,   137,   241,   242,
      86,   328,   615,   698,   699,   700,    87,   392,    88,   623,
     537,   648,   649,   650,    89,   313,   449,   586,    90,   212,
     454,   455,    91,   215,   317,   318,    92,   211,   451,   452,
      93,   271,   395,   396,    94,    95,   218,   323,   324,    96,
     223,   332,   333,    97,   226,   335,   336,    98,   229,   338,
     339,    99,   191,   296,   297,   299,   430,   431,   100,   194,
     301,   302,   304,   438,   439,   101,   187,   292,   288,   289,
     291,   420,   421,   188,   294,   102,   176,   274,   275,   103,
     104,   180,   277,   278,   712,   770,   869,   105,   106,   107,
     108,   811,   812,   813,   814,   815,   816,   817,   818,   654,
     820,   821,   109,   655,   110,   111,   112,   113,   114,   115,
     116,   117,   823,   118,   119,   422,   560,   661,   662,   676,
     563,   665,   666,   677,   120,   161,   263,   264,   121,   154,
     155,   122,   582,   201,   267,   308,   738,   739,   740,   939,
     846,   612,   694,   756,   763,   695,   696,   123,   124,   125,
     545,   863,   946,   126,   127,   306,   674,   128,   234,   587,
     130,   305,   673,   442,   577,   578,   579,   733,   830,   831,
     832,   899,   933,   934,   936,   960,   961,   517,   889,   833,
     834,   897,   835,   999,  1008,   967,   983,   836,   837,   361,
     690,   748,   911,   270,   390,   391,   641,  1024,  1004,   994,
    1014,   473,   474,   475,   838,   893,   894,   839,   896,   840,
     841,   895,   842,   495,   630,   631,   476,   477,   364,   237,
     134,   330,   853,   942
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     156,   157,   158,   133,   493,   163,   164,   165,   166,   167,
     168,   169,   170,   196,   197,   131,   172,   423,   132,   343,
     181,   182,   183,   424,   418,   432,   419,   340,   593,   705,
     440,   325,   428,   653,   429,   866,   393,   436,   397,   437,
     189,   192,   195,   417,   416,   220,   656,   417,   345,   417,
     230,   585,   417,   208,   913,   657,  -560,   552,   553,   554,
     555,   174,   450,    27,    28,   209,   138,    27,    28,    27,
      28,   219,    27,    28,   625,   626,   627,   453,   224,   227,
     184,   185,   643,   184,   185,    27,    28,    27,    28,    27,
      28,   178,   806,   184,   185,   184,   185,   184,   185,    29,
     141,   135,   147,   948,   150,   644,   645,   646,   159,   213,
     855,   703,    35,   945,    35,    27,    28,   239,   235,   772,
     311,   444,   951,   344,   446,   144,   807,   819,   216,   561,
     240,   637,   185,   638,   269,  -558,    29,   767,   915,   258,
    -560,   479,    35,   970,   268,   653,    59,   423,   265,   822,
     231,   826,   647,   827,   418,   492,   419,   432,   656,    62,
     828,   394,   480,   480,   428,   440,   429,   987,  1025,  1026,
     985,   506,   436,   636,   437,   697,   481,   491,   175,  1000,
     658,   261,   139,   507,  -560,   589,  -560,   262,   568,   680,
     806,  1041,   572,  1007,   978,   703,    62,   564,   186,   903,
     591,   190,   236,   639,   870,   697,   236,   259,   179,   260,
     765,   193,   721,   222,   709,   225,   142,   228,   973,   136,
     148,   329,   151,   342,   807,   819,   160,   214,   628,   810,
     629,   329,   600,   601,   602,   603,   604,   981,   312,   607,
     988,   145,   825,   610,   217,   562,   663,   822,   991,   826,
     508,   827,  1005,  1006,   388,   580,   581,   664,   828,   417,
     995,   416,   643,   509,     4,   686,   687,    27,    28,   417,
     651,   153,   652,   930,  1015,  1016,  1029,  1030,   931,    27,
      28,   162,   932,  1019,  1035,   644,   645,   646,   534,    27,
      28,  1027,   198,   497,    35,   173,   498,   535,  1037,  1038,
     478,   362,   346,   363,  1039,   347,   184,   185,   659,   348,
     349,   350,   351,   352,   353,   354,   355,   356,   357,   177,
     358,   202,   359,   360,   199,   200,    59,   810,   272,   273,
     279,   280,   647,   281,   367,   368,   625,   626,   627,    29,
     825,   282,   283,   284,   285,   286,   287,    29,   701,   319,
     702,    27,    28,   221,   972,   320,   321,   322,   757,   758,
     759,   760,   233,   761,   628,   762,   629,   750,   751,   752,
     753,   754,   755,   210,   203,   204,   205,   231,   171,   206,
     232,   515,   651,   516,   652,   238,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,   370,   371,    60,    61,    62,   243,   736,
     551,   737,   862,   681,   682,   683,   684,   685,    64,   246,
     688,   373,   374,   692,   574,   575,   576,   249,   566,    27,
      28,   735,   701,   252,   702,   255,   570,   693,  -363,  -363,
      74,   742,   743,   744,   376,   377,   773,   266,   133,   379,
     380,   382,   383,   269,   386,   387,   400,   401,   276,   824,
     131,   621,   290,   132,   403,   404,   808,   293,   809,   414,
     415,   426,   427,   736,   307,   737,   434,   435,   457,   458,
     616,   463,   464,   483,   484,   617,   486,   487,   619,   489,
     490,   543,   544,   725,   726,   729,   730,   633,   906,   480,
     295,   955,   956,   964,   965,   968,   969,   890,   891,  1033,
    1034,   298,   850,   851,   923,   924,   300,   829,   309,   303,
     314,   315,   316,   326,   327,   975,   331,   334,   337,    29,
      40,   389,   917,   448,   365,   918,   640,   849,   366,   441,
     369,   372,   375,   447,   450,   453,   378,   381,   384,   385,
     667,   398,   672,   399,   402,   405,   406,   824,   407,   408,
     171,   409,   410,   411,   808,   412,   809,   494,    42,    43,
      44,    45,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,   413,   133,    60,    61,    62,
     425,    63,   433,   456,   459,   510,   460,   513,   131,   461,
      64,   132,   916,   462,   482,   485,   488,   496,   499,   514,
     500,   501,   706,   707,   708,   829,   502,   503,   504,   505,
     511,   518,    74,   512,   520,   522,   524,   526,   528,   530,
     716,   717,   718,   719,   531,   533,  -316,   536,   538,   539,
     540,   542,   541,   547,   557,   549,   550,   720,   556,   583,
     559,   584,   588,   605,   595,   596,   597,   598,   606,   904,
     608,  1011,   959,   907,   908,   614,   749,   611,   609,   957,
     613,   958,   624,   634,   632,   635,   660,   417,  1028,   668,
     669,   670,   675,   671,   764,   678,   693,   959,   689,   711,
     713,   723,   714,   715,   957,   724,   958,   727,   768,   732,
     728,   741,   747,   745,   746,   769,   771,   774,   845,   868,
     775,   776,   778,   779,   843,   844,   847,   852,   854,   940,
     865,   871,   872,   875,   944,   888,   947,   892,   928,  -456,
     898,   905,   133,   902,   909,   910,   861,   912,   919,   935,
     937,   329,   943,   920,   921,   938,   974,   966,   976,   949,
     950,   993,  1003,   864,   952,   953,   867,   954,  1013,   962,
    1023,   971,     5,   963,   344,   529,   980,  1001,   873,   874,
     519,   876,   877,   878,   879,   880,   881,   882,   883,   884,
     885,   886,   887,   984,   986,   990,   989,   996,  1009,  1017,
      27,    28,    29,   998,  1018,  1020,  1021,  1036,   521,  1031,
     523,   997,   525,  1040,   766,   704,   722,   592,   527,   594,
     590,   618,   622,  1010,   546,   571,   620,    35,   599,   532,
     558,   548,    40,    41,   777,   569,   780,   207,   129,   565,
     133,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,   567,    59,
      60,    61,    62,   573,    63,   914,   848,   734,   731,   901,
     443,   977,   979,    64,   929,   341,    65,    66,   642,   710,
     691,   927,   310,     0,   445,     0,    71,     0,     0,    72,
       0,     0,   941,    73,     0,    74,     0,     0,   781,   417,
       0,     0,     0,   133,   133,   926,   133,     0,     0,     0,
     782,     0,     0,     0,   643,     0,     0,   925,     0,    27,
      28,   783,     0,     0,     0,   784,   785,   786,   787,   788,
     789,   790,   791,   792,     0,     0,     0,   644,   793,   794,
     795,     0,     0,     0,     0,     0,    35,     0,   982,     0,
       0,    40,    41,   796,   797,   798,   799,   800,     0,   801,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,   802,    59,    60,
      61,    62,     0,    63,   803,     0,     0,     0,     0,     0,
    1002,     0,    64,   992,     0,    65,    66,     0,     0,     0,
    1012,     0,     0,     0,     0,    71,     0,     0,    72,     0,
    1022,   804,    73,     0,    74,     0,     0,   805,     0,     0,
    1032,     0,     0,     0,     6,     0,     7,     8,     9,    10,
      11,    12,    13,     0,    14,    15,    16,    17,     0,     0,
       0,    18,    19,    20,   900,    21,    22,    23,     0,    24,
      25,    26,     0,    27,    28,    29,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,     0,     0,     0,
       0,     0,     0,     0,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,     0,    59,    60,    61,    62,     0,    63,     0,     0,
       0,     0,     0,     0,     0,     0,    64,     0,     0,    65,
      66,    67,    68,    69,    70,    27,    28,    29,     0,    71,
       0,     0,    72,     0,     0,     0,    73,     0,    74,    75,
      76,     0,    77,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    35,     0,     0,     0,     0,    40,    41,     0,
       0,     0,     0,     0,     0,     0,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,     0,    59,    60,    61,    62,     0,    63,
       0,     0,     0,     0,     0,     0,     0,     0,    64,     0,
       0,    65,    66,   781,   417,     0,     0,     0,     0,     0,
       0,    71,     0,     0,    72,   782,     0,     0,    73,   643,
      74,     0,     0,     0,    27,    28,   783,     0,     0,     0,
     784,   785,   786,   787,   788,   789,   790,   791,   792,     0,
       0,     0,   644,   793,   794,   795,     0,     0,     0,     0,
     679,    35,     0,     0,     0,     0,    40,    41,   796,   797,
     798,   799,   800,     0,   801,    42,    43,    44,    45,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,   802,    59,    60,    61,    62,    29,    63,   803,
       0,     0,     0,     0,     0,     0,     0,    64,     0,     0,
      65,    66,     0,     0,     0,     0,     0,     0,     0,     0,
      71,     0,     0,    72,     0,     0,   804,    73,   171,    74,
       0,     0,   805,     0,     0,     0,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,     0,     0,    60,    61,    62,    29,    63,
     856,   465,   466,   467,   468,   469,   470,   471,    64,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   472,     0,     0,     0,     0,     0,   171,
      74,     0,     0,     0,     0,     0,     0,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    29,     0,    60,    61,    62,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    64,
     857,   858,     0,     0,     0,     0,     0,     0,   859,   543,
     544,   860,     0,     0,     0,   171,     0,     0,     0,     0,
       0,    74,     0,    42,    43,    44,    45,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
     922,    29,    60,    61,    62,     0,    63,   803,     0,     0,
       0,     0,     0,     0,     0,    64,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    71,     0,
       0,     0,   171,     0,     0,     0,     0,    74,     0,     0,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,   922,    29,    60,
      61,    62,     0,    63,     0,     0,     0,     0,     0,     0,
       0,     0,    64,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    71,     0,     0,     0,   171,
       0,     0,     0,     0,    74,     0,     0,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,     0,     0,    60,    61,    62,     0,
      63,     0,     0,     0,     0,     0,     0,     0,     0,    64,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    71,     0,     0,     0,     0,     0,     0,     0,
       0,    74
};

static const yytype_int16 yycheck[] =
{
      13,    14,    15,     3,   344,    18,    19,    20,    21,    22,
      23,    24,    25,    40,    41,     3,    26,   290,     3,   234,
      33,    34,    35,   292,   290,   298,   290,   231,   456,   624,
     303,   218,   298,   536,   298,   767,    34,   303,   271,   303,
      37,    38,    39,    12,     4,    72,   536,    12,   235,    12,
      77,   448,    12,    63,   866,    34,    34,   408,   409,   410,
     411,    35,    34,    32,    33,    65,    36,    32,    33,    32,
      33,    71,    32,    33,    17,    18,    19,    34,    75,    76,
      34,    35,    27,    34,    35,    32,    33,    32,    33,    32,
      33,    35,   732,    34,    35,    34,    35,    34,    35,    34,
      36,    34,    34,   915,    34,    50,    51,    52,    34,    34,
     756,   614,    59,   912,    59,    32,    33,   138,    34,   714,
      34,   308,    34,   152,   311,    36,   732,   732,    36,    36,
     151,    34,    35,    36,   163,   152,    34,   705,   870,   152,
     118,   328,    59,   947,   171,   648,    91,   420,   161,   732,
     167,   732,    97,   732,   420,   342,   420,   430,   648,    94,
     732,   159,   154,   154,   430,   438,   430,   971,  1015,  1016,
     969,   155,   438,   513,   438,   122,   168,   168,   152,   991,
     159,   134,   152,   167,   162,   157,   164,   140,   157,   586,
     830,  1038,   157,   997,   157,   698,    94,   157,   152,   845,
     157,   152,   118,   106,   772,   122,   118,    31,   152,    33,
     157,   152,   157,   152,   157,   152,   152,   152,   950,   152,
     152,   221,   152,   233,   830,   830,   152,   152,   494,   732,
     494,   231,   465,   466,   467,   468,   469,   963,   152,   472,
     972,   152,   732,   476,   152,   152,   132,   830,   980,   830,
     155,   830,   995,   996,   267,   442,   443,   143,   830,    12,
     986,     4,    27,   168,     0,   605,   606,    32,    33,    12,
     536,    31,   536,   133,  1005,  1006,  1019,  1020,   138,    32,
      33,    35,   142,  1009,  1027,    50,    51,    52,   154,    32,
      33,  1017,    76,   152,    59,   152,   155,   163,  1029,  1030,
     327,   162,   152,   164,  1035,   155,    34,    35,   541,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   168,    35,
     170,    79,   172,   173,    64,    65,    91,   830,   138,   139,
     135,   136,    97,   138,   153,   154,    17,    18,    19,    34,
     830,   146,   147,   148,   149,   150,   151,    34,   614,   137,
     614,    32,    33,   167,   949,   143,   144,   145,   159,   160,
     161,   162,    30,   164,   630,   166,   630,   160,   161,   162,
     163,   164,   165,    34,    74,    75,    76,   167,    65,    79,
      94,    34,   648,    36,   648,   106,    73,    74,    75,    76,
      77,    78,    79,    80,    81,    82,    83,    84,    85,    86,
      87,    88,    89,   153,   154,    92,    93,    94,   138,   675,
     407,   675,   763,   600,   601,   602,   603,   604,   105,   138,
     607,   153,   154,   610,    66,    67,    68,   138,   425,    32,
      33,    34,   698,   138,   698,   138,   433,   152,   153,   154,
     127,   681,   682,   683,   153,   154,   715,    35,   448,   153,
     154,   153,   154,   163,   153,   154,   153,   154,   138,   732,
     448,   488,   156,   448,   153,   154,   732,   106,   732,   153,
     154,   153,   154,   739,    34,   739,   153,   154,   153,   154,
     480,   153,   154,   153,   154,   482,   153,   154,   485,   153,
     154,   115,   116,   153,   154,   153,   154,   497,   153,   154,
     138,   153,   154,   153,   154,   153,   154,   797,   798,  1025,
    1026,   156,   745,   746,   893,   894,   138,   732,    76,   156,
     156,   156,   138,   152,   152,   953,   138,   138,   138,    34,
      64,    34,   872,   156,   155,   875,   533,   741,   155,   169,
     155,   155,   155,   162,    34,    34,   155,   155,   155,   155,
     563,   155,   579,   155,   155,   155,   155,   830,   155,   155,
      65,   155,   155,   155,   830,   155,   830,   156,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,   155,   586,    92,    93,    94,
     155,    96,   155,   155,   155,   171,   155,   152,   586,   155,
     105,   586,   871,   155,   155,   155,   155,   153,   155,    96,
     155,   155,   625,   626,   627,   830,   155,   155,   155,   155,
     155,   106,   127,   155,    36,    36,    36,    34,    34,    34,
     643,   644,   645,   646,   106,   155,   160,   156,    34,    95,
     153,    35,   160,    35,   106,    36,    36,   647,    34,   158,
     152,    34,   158,   152,    36,    36,    36,    36,   152,   846,
     153,  1001,   935,   850,   851,   156,   693,   155,   154,   935,
     153,   935,   153,   155,   158,   155,   141,    12,  1018,   158,
     158,   158,   156,   154,   697,   153,   152,   960,    96,    17,
     153,    34,   153,   169,   960,   155,   960,   155,   711,   156,
     155,   152,   126,   153,   153,    18,   158,    34,   155,    19,
     158,    36,    36,    36,   158,   158,   157,   119,   153,   906,
     158,   160,   152,   152,   911,    71,   913,   169,    34,   166,
     152,   158,   732,   166,   152,   155,   763,   152,   169,   156,
      34,   741,   106,   169,   169,   154,    34,   170,    34,   153,
     153,    49,    48,   763,   155,   155,   769,   155,    37,   152,
      47,   948,     1,   158,   152,   383,   153,   152,   781,   782,
     368,   784,   785,   786,   787,   788,   789,   790,   791,   792,
     793,   794,   795,   158,   158,   158,   973,   158,   158,   158,
      32,    33,    34,   170,   152,   158,   153,   153,   371,   171,
     374,   988,   377,   171,   698,   623,   648,   454,   380,   458,
     451,   484,   490,  1000,   401,   435,   487,    59,   464,   387,
     415,   404,    64,    65,   726,   430,   730,    62,     3,   420,
     830,    73,    74,    75,    76,    77,    78,    79,    80,    81,
      82,    83,    84,    85,    86,    87,    88,    89,   427,    91,
      92,    93,    94,   438,    96,   868,   739,   674,   671,   830,
     306,   956,   960,   105,   897,   232,   108,   109,   534,   630,
     609,   896,   208,    -1,   310,    -1,   118,    -1,    -1,   121,
      -1,    -1,   909,   125,    -1,   127,    -1,    -1,    11,    12,
      -1,    -1,    -1,   893,   894,   895,   896,    -1,    -1,    -1,
      23,    -1,    -1,    -1,    27,    -1,    -1,   895,    -1,    32,
      33,    34,    -1,    -1,    -1,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    -1,    -1,    -1,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    -1,    59,    -1,   965,    -1,
      -1,    64,    65,    66,    67,    68,    69,    70,    -1,    72,
      73,    74,    75,    76,    77,    78,    79,    80,    81,    82,
      83,    84,    85,    86,    87,    88,    89,    90,    91,    92,
      93,    94,    -1,    96,    97,    -1,    -1,    -1,    -1,    -1,
     993,    -1,   105,   983,    -1,   108,   109,    -1,    -1,    -1,
    1003,    -1,    -1,    -1,    -1,   118,    -1,    -1,   121,    -1,
    1013,   124,   125,    -1,   127,    -1,    -1,   130,    -1,    -1,
    1023,    -1,    -1,    -1,     3,    -1,     5,     6,     7,     8,
       9,    10,    11,    -1,    13,    14,    15,    16,    -1,    -1,
      -1,    20,    21,    22,   157,    24,    25,    26,    -1,    28,
      29,    30,    -1,    32,    33,    34,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    73,    74,    75,    76,    77,    78,
      79,    80,    81,    82,    83,    84,    85,    86,    87,    88,
      89,    -1,    91,    92,    93,    94,    -1,    96,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,
     109,   110,   111,   112,   113,    32,    33,    34,    -1,   118,
      -1,    -1,   121,    -1,    -1,    -1,   125,    -1,   127,   128,
     129,    -1,   131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    59,    -1,    -1,    -1,    -1,    64,    65,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    75,    76,
      77,    78,    79,    80,    81,    82,    83,    84,    85,    86,
      87,    88,    89,    -1,    91,    92,    93,    94,    -1,    96,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   105,    -1,
      -1,   108,   109,    11,    12,    -1,    -1,    -1,    -1,    -1,
      -1,   118,    -1,    -1,   121,    23,    -1,    -1,   125,    27,
     127,    -1,    -1,    -1,    32,    33,    34,    -1,    -1,    -1,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    -1,
      -1,    -1,    50,    51,    52,    53,    -1,    -1,    -1,    -1,
     157,    59,    -1,    -1,    -1,    -1,    64,    65,    66,    67,
      68,    69,    70,    -1,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    83,    84,    85,    86,    87,
      88,    89,    90,    91,    92,    93,    94,    34,    96,    97,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,
     108,   109,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     118,    -1,    -1,   121,    -1,    -1,   124,   125,    65,   127,
      -1,    -1,   130,    -1,    -1,    -1,    73,    74,    75,    76,
      77,    78,    79,    80,    81,    82,    83,    84,    85,    86,
      87,    88,    89,    -1,    -1,    92,    93,    94,    34,    96,
      36,    98,    99,   100,   101,   102,   103,   104,   105,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    65,
     127,    -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    83,    84,    85,
      86,    87,    88,    89,    34,    -1,    92,    93,    94,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   105,
     106,   107,    -1,    -1,    -1,    -1,    -1,    -1,   114,   115,
     116,   117,    -1,    -1,    -1,    65,    -1,    -1,    -1,    -1,
      -1,   127,    -1,    73,    74,    75,    76,    77,    78,    79,
      80,    81,    82,    83,    84,    85,    86,    87,    88,    89,
      90,    34,    92,    93,    94,    -1,    96,    97,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   118,    -1,
      -1,    -1,    65,    -1,    -1,    -1,    -1,   127,    -1,    -1,
      73,    74,    75,    76,    77,    78,    79,    80,    81,    82,
      83,    84,    85,    86,    87,    88,    89,    90,    34,    92,
      93,    94,    -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   105,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   118,    -1,    -1,    -1,    65,
      -1,    -1,    -1,    -1,   127,    -1,    -1,    73,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    83,    84,    85,
      86,    87,    88,    89,    -1,    -1,    92,    93,    94,    -1,
      96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   118,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   127
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   175,   176,   177,     0,   176,     3,     5,     6,     7,
       8,     9,    10,    11,    13,    14,    15,    16,    20,    21,
      22,    24,    25,    26,    28,    29,    30,    32,    33,    34,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    73,    74,    75,    76,    77,    78,    79,    80,
      81,    82,    83,    84,    85,    86,    87,    88,    89,    91,
      92,    93,    94,    96,   105,   108,   109,   110,   111,   112,
     113,   118,   121,   125,   127,   128,   129,   131,   178,   179,
     180,   184,   188,   192,   196,   200,   204,   210,   212,   218,
     222,   226,   230,   234,   238,   239,   243,   247,   251,   255,
     262,   269,   279,   283,   284,   291,   292,   293,   294,   306,
     308,   309,   310,   311,   312,   313,   314,   315,   317,   318,
     328,   332,   335,   351,   352,   353,   357,   358,   361,   363,
     364,   392,   416,   420,   424,    34,   152,   201,    36,   152,
     181,    36,   152,   185,    36,   152,   189,    34,   152,   193,
      34,   152,   197,    31,   333,   334,   333,   333,   333,    34,
     152,   329,    35,   333,   333,   333,   333,   333,   333,   333,
     333,    65,   424,   152,    35,   152,   280,    35,    35,   152,
     285,   333,   333,   333,    34,    35,   152,   270,   277,   277,
     152,   256,   277,   152,   263,   277,   351,   351,    76,    64,
      65,   337,    79,    74,    75,    76,    79,   352,   424,   420,
      34,   231,   223,    34,   152,   227,    36,   152,   240,   420,
     351,   167,   152,   244,   277,   152,   248,   277,   152,   252,
     351,   167,    94,    30,   362,    34,   118,   423,   106,   138,
     151,   202,   203,   138,   182,   183,   138,   186,   187,   138,
     190,   191,   138,   194,   195,   138,   198,   199,   333,    31,
      33,   134,   140,   330,   331,   333,    35,   338,   351,   163,
     397,   235,   138,   139,   281,   282,   138,   286,   287,   135,
     136,   138,   146,   147,   148,   149,   150,   151,   272,   273,
     156,   274,   271,   106,   278,   138,   257,   258,   156,   259,
     138,   264,   265,   156,   266,   365,   359,    34,   339,    76,
     423,    34,   152,   219,   156,   156,   138,   228,   229,   137,
     143,   144,   145,   241,   242,   397,   152,   152,   205,   420,
     425,   138,   245,   246,   138,   249,   250,   138,   253,   254,
     425,   353,   424,   364,   152,   397,   152,   155,   159,   160,
     161,   162,   163,   164,   165,   166,   167,   168,   170,   172,
     173,   393,   162,   164,   422,   155,   155,   153,   154,   155,
     153,   154,   155,   153,   154,   155,   153,   154,   155,   153,
     154,   155,   153,   154,   155,   155,   153,   154,   333,    34,
     398,   399,   211,    34,   159,   236,   237,   339,   155,   155,
     153,   154,   155,   153,   154,   155,   155,   155,   155,   155,
     155,   155,   155,   155,   153,   154,     4,    12,   234,   238,
     275,   276,   319,   323,   278,   155,   153,   154,   234,   238,
     260,   261,   323,   155,   153,   154,   234,   238,   267,   268,
     323,   169,   367,   367,   397,   422,   397,   162,   156,   220,
      34,   232,   233,    34,   224,   225,   155,   153,   154,   155,
     155,   155,   155,   153,   154,    98,    99,   100,   101,   102,
     103,   104,   120,   405,   406,   407,   420,   421,   351,   397,
     154,   168,   155,   153,   154,   155,   153,   154,   155,   153,
     154,   168,   397,   405,   156,   417,   153,   152,   155,   155,
     155,   155,   155,   155,   155,   155,   155,   167,   155,   168,
     171,   155,   155,   152,    96,    34,    36,   381,   106,   203,
      36,   183,    36,   187,    36,   191,    34,   195,    34,   199,
      34,   106,   331,   155,   154,   163,   156,   214,    34,    95,
     153,   160,    35,   115,   116,   354,   282,    35,   287,    36,
      36,   277,   354,   354,   354,   354,    34,   106,   273,   152,
     320,    36,   152,   324,   157,   276,   277,   258,   157,   261,
     277,   265,   157,   268,    66,    67,    68,   368,   369,   370,
     397,   397,   336,   158,    34,   179,   221,   363,   158,   157,
     233,   157,   225,   381,   229,    36,    36,    36,    36,   242,
     339,   339,   339,   339,   339,   152,   152,   339,   153,   154,
     339,   155,   345,   153,   156,   206,   420,   277,   246,   277,
     250,   351,   254,   213,   153,    17,    18,    19,   234,   238,
     418,   419,   158,   420,   155,   155,   405,    34,    36,   106,
     277,   400,   399,    27,    50,    51,    52,    97,   215,   216,
     217,   234,   238,   294,   303,   307,   335,    34,   159,   339,
     141,   321,   322,   132,   143,   325,   326,   333,   158,   158,
     158,   154,   351,   366,   360,   156,   323,   327,   153,   157,
     179,   397,   397,   397,   397,   397,   405,   405,   397,    96,
     394,   407,   397,   152,   346,   349,   350,   122,   207,   208,
     209,   234,   238,   294,   214,   394,   333,   333,   333,   157,
     419,    17,   288,   153,   153,   169,   333,   333,   333,   333,
     420,   157,   216,    34,   155,   153,   154,   155,   155,   153,
     154,   369,   156,   371,   371,    34,   234,   238,   340,   341,
     342,   152,   345,   345,   345,   153,   153,   126,   395,   351,
     160,   161,   162,   163,   164,   165,   347,   159,   160,   161,
     162,   164,   166,   348,   333,   157,   208,   395,   333,    18,
     289,   158,   394,   278,    34,   158,    36,   322,    36,    36,
     326,    11,    23,    34,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    51,    52,    53,    66,    67,    68,    69,
      70,    72,    90,    97,   124,   130,   204,   218,   234,   238,
     294,   295,   296,   297,   298,   299,   300,   301,   302,   303,
     304,   305,   307,   316,   323,   335,   357,   358,   361,   364,
     372,   373,   374,   383,   384,   386,   391,   392,   408,   411,
     413,   414,   416,   158,   158,   155,   344,   157,   342,   425,
     339,   339,   119,   426,   153,   349,    36,   106,   107,   114,
     117,   351,   354,   355,   424,   158,   426,   333,    19,   290,
     395,   160,   152,   333,   333,   152,   333,   333,   333,   333,
     333,   333,   333,   333,   333,   333,   333,   333,    71,   382,
     382,   382,   169,   409,   410,   415,   412,   385,   152,   375,
     157,   373,   166,   349,   397,   158,   153,   397,   397,   152,
     155,   396,   152,   396,   333,   426,   278,   405,   405,   169,
     169,   169,    90,   411,   411,   392,   420,   413,    34,   386,
     133,   138,   142,   376,   377,   156,   378,    34,   154,   343,
     397,   351,   427,   106,   397,   346,   356,   397,   396,   153,
     153,    34,   155,   155,   155,   153,   154,   234,   238,   323,
     379,   380,   152,   158,   153,   154,   170,   389,   153,   154,
     389,   397,   394,   426,    34,   381,    34,   377,   157,   380,
     153,   327,   351,   390,   158,   346,   158,   389,   426,   397,
     158,   426,   420,    49,   403,   327,   158,   397,   170,   387,
     396,   152,   333,    48,   402,   403,   403,   389,   388,   158,
     397,   405,   333,    37,   404,   402,   402,   158,   152,   327,
     158,   153,   333,    47,   401,   404,   404,   327,   405,   403,
     403,   171,   333,   401,   401,   403,   153,   402,   402,   402,
     171,   404
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   174,   175,   175,   177,   176,   178,   178,   178,   178,
     178,   178,   178,   178,   178,   178,   178,   178,   178,   178,
     178,   178,   178,   178,   178,   178,   178,   178,   178,   178,
     178,   178,   178,   178,   178,   178,   178,   178,   178,   178,
     178,   178,   178,   178,   179,   179,   179,   179,   179,   179,
     179,   179,   179,   179,   179,   179,   180,   181,   181,   182,
     182,   183,   184,   185,   185,   186,   186,   187,   188,   189,
     189,   190,   190,   191,   192,   193,   193,   194,   194,   195,
     196,   197,   197,   198,   198,   199,   200,   201,   201,   202,
     202,   203,   203,   204,   205,   205,   206,   207,   207,   208,
     208,   208,   208,   209,   211,   210,   213,   212,   214,   215,
     215,   216,   216,   216,   216,   216,   216,   216,   216,   216,
     217,   219,   218,   220,   220,   221,   221,   223,   222,   224,
     224,   225,   226,   227,   227,   228,   228,   229,   231,   230,
     232,   232,   233,   235,   234,   236,   236,   236,   236,   237,
     237,   238,   239,   240,   240,   240,   241,   241,   242,   242,
     242,   242,   243,   244,   244,   245,   245,   246,   247,   248,
     248,   249,   249,   250,   251,   252,   252,   253,   253,   254,
     255,   256,   256,   257,   257,   258,   259,   259,   260,   260,
     261,   261,   261,   262,   263,   263,   264,   264,   265,   266,
     266,   267,   267,   268,   268,   268,   269,   269,   271,   270,
     270,   272,   272,   273,   273,   273,   273,   273,   273,   273,
     273,   273,   274,   274,   275,   275,   276,   276,   276,   276,
     277,   277,   278,   278,   279,   280,   280,   281,   281,   282,
     282,   283,   284,   285,   285,   286,   286,   287,   288,   288,
     289,   289,   290,   290,   291,   292,   293,   294,   295,   296,
     297,   298,   299,   300,   301,   302,   303,   304,   305,   306,
     307,   308,   309,   310,   311,   312,   313,   314,   315,   316,
     317,   318,   319,   320,   321,   321,   322,   323,   324,   324,
     324,   325,   325,   326,   326,   327,   327,   328,   329,   329,
     330,   330,   331,   331,   332,   333,   334,   334,   336,   335,
     337,   337,   337,   338,   338,   339,   339,   340,   340,   341,
     341,   342,   342,   342,   343,   343,   344,   344,   345,   345,
     346,   346,   347,   347,   347,   347,   347,   347,   348,   348,
     348,   348,   348,   348,   348,   349,   350,   350,   351,   351,
     352,   352,   353,   354,   354,   355,   355,   355,   355,   355,
     355,   355,   355,   356,   356,   356,   357,   357,   359,   360,
     358,   362,   361,   363,   365,   366,   364,   367,   367,   368,
     368,   369,   370,   370,   370,   370,   371,   371,   372,   372,
     372,   373,   373,   373,   373,   373,   373,   373,   373,   373,
     373,   373,   373,   373,   373,   373,   373,   373,   373,   373,
     373,   373,   373,   373,   373,   373,   373,   373,   373,   373,
     373,   373,   373,   373,   373,   373,   374,   375,   376,   376,
     377,   377,   377,   378,   378,   379,   379,   380,   380,   380,
     381,   381,   382,   382,   383,   385,   384,   384,   386,   387,
     388,   387,   389,   390,   389,   391,   391,   392,   392,   392,
     392,   393,   393,   393,   393,   393,   393,   393,   393,   393,
     393,   393,   393,   393,   393,   393,   393,   393,   393,   393,
     393,   393,   393,   393,   393,   393,   393,   393,   393,   393,
     394,   394,   395,   395,   396,   396,   397,   397,   398,   398,
     399,   399,   400,   400,   400,   400,   401,   401,   402,   402,
     403,   403,   404,   404,   405,   406,   406,   406,   407,   407,
     407,   407,   407,   407,   407,   407,   407,   409,   408,   410,
     408,   408,   412,   411,   411,   413,   413,   415,   414,   414,
     416,   417,   417,   418,   418,   419,   419,   419,   419,   419,
     420,   420,   421,   422,   422,   423,   423,   423,   424,   424,
     424,   424,   424,   424,   424,   424,   424,   424,   424,   424,
     424,   424,   424,   424,   424,   424,   424,   424,   424,   424,
     424,   424,   424,   424,   424,   424,   424,   424,   425,   425,
     426,   426,   427,   427,   427
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     2,     1,     3,     1,
       3,     3,     2,     1,     3,     1,     3,     3,     2,     1,
       3,     1,     3,     3,     2,     1,     3,     1,     3,     3,
       3,     1,     3,     1,     3,     3,     2,     2,     3,     1,
       3,     3,     3,     5,     0,     3,     4,     1,     2,     1,
       1,     1,     1,     2,     0,     5,     0,     6,     4,     1,
       2,     1,     1,     1,     1,     2,     2,     1,     1,     1,
      14,     0,     5,     0,     3,     1,     2,     0,     5,     1,
       2,     1,     2,     1,     3,     1,     3,     3,     0,     5,
       1,     2,     1,     0,     5,     1,     2,     3,     4,     1,
       3,     1,     3,     0,     1,     3,     1,     3,     3,     3,
       3,     3,     2,     1,     3,     1,     3,     3,     2,     1,
       3,     1,     3,     3,     2,     1,     3,     1,     3,     3,
       3,     1,     3,     1,     3,     3,     0,     4,     1,     2,
       1,     1,     1,     3,     1,     3,     1,     3,     3,     0,
       4,     1,     2,     1,     1,     1,     3,     3,     0,     3,
       3,     1,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     0,     4,     1,     2,     1,     1,     1,     1,
       1,     1,     0,     1,     2,     1,     3,     1,     3,     3,
       3,     2,     2,     1,     3,     1,     3,     3,     0,     2,
       0,     2,     0,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     3,     1,     3,     3,     3,     0,     1,
       3,     1,     3,     3,     3,     0,     1,     3,     1,     3,
       1,     3,     3,     3,     4,     2,     1,     2,     0,     9,
       0,     1,     1,     0,     1,     0,     1,     0,     1,     1,
       2,     1,     1,     4,     0,     1,     0,     2,     0,     2,
       1,     3,     1,     1,     1,     1,     1,     1,     0,     1,
       1,     1,     1,     1,     1,     3,     0,     3,     2,     1,
       1,     3,     1,     1,     1,     1,     4,     1,     1,     1,
       1,     1,     1,     0,     1,     3,     6,    12,     0,     0,
       8,     0,     3,     4,     0,     0,     8,     0,     2,     1,
       3,     2,     0,     1,     1,     1,     0,     3,     0,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       2,     2,     3,     3,     3,     2,     3,     3,     1,     3,
       3,     3,     3,     0,     4,     1,     2,     1,     1,     1,
       1,     1,     0,     1,    12,     0,     3,     1,    11,     0,
       0,     6,     0,     0,     7,     0,     1,    17,     7,    17,
      16,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     3,
       3,     1,     2,     2,     1,     2,     2,     2,     1,     2,
       0,     1,     0,     1,     0,     2,     0,     3,     1,     3,
       1,     3,     1,     5,     1,     1,     0,     2,     0,     2,
       0,     2,     0,     2,     1,     0,     1,     3,     4,     4,
       4,     3,     3,     6,     6,     3,     2,     0,     3,     0,
       3,     1,     0,     3,     1,     1,     1,     0,     3,     1,
       8,     0,     3,     1,     2,     1,     1,     2,     2,     2,
       4,     3,     3,     0,     1,     0,     3,     2,     1,     4,
       2,     2,     1,     1,     2,     1,     1,     2,     2,     3,
       1,     1,     1,     2,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       0,     4,     0,     1,     3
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
  case 4: /* $@1: %empty  */
#line 580 "sipgen\\metasrc\\parser.y"
            {
            /*
             * We don't do these in parserEOF() because the parser is reading
             * ahead and that would be too early.
             */

            if (previousFile != NULL)
            {
                handleEOF();

                if (currentContext.prevmod != NULL)
                    handleEOM();

                free(previousFile);
                previousFile = NULL;
            }
    }
#line 2641 "sipgen\\parser.c"
    break;

  case 55: /* nsstatement: typehdrcode  */
#line 650 "sipgen\\metasrc\\parser.y"
                    {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope == NULL)
                    yyerror("%TypeHeaderCode can only be used in a namespace, class or mapped type");

                appendCodeBlock(&scope->iff->hdrcode, (yyvsp[0].codeb));
            }
        }
#line 2657 "sipgen\\parser.c"
    break;

  case 56: /* defdocstringfmt: TK_DEFDOCSTRFMT defdocstringfmt_args  */
#line 663 "sipgen\\metasrc\\parser.y"
                                                      {
            if (notSkipping())
                currentModule->defdocstringfmt = convertFormat((yyvsp[0].defdocstringfmt).name);
        }
#line 2666 "sipgen\\parser.c"
    break;

  case 57: /* defdocstringfmt_args: TK_STRING_VALUE  */
#line 669 "sipgen\\metasrc\\parser.y"
                                        {
            resetLexerState();

            (yyval.defdocstringfmt).name = (yyvsp[0].text);
        }
#line 2676 "sipgen\\parser.c"
    break;

  case 58: /* defdocstringfmt_args: '(' defdocstringfmt_arg_list ')'  */
#line 674 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.defdocstringfmt) = (yyvsp[-1].defdocstringfmt);
        }
#line 2684 "sipgen\\parser.c"
    break;

  case 60: /* defdocstringfmt_arg_list: defdocstringfmt_arg_list ',' defdocstringfmt_arg  */
#line 680 "sipgen\\metasrc\\parser.y"
                                                         {
            (yyval.defdocstringfmt) = (yyvsp[-2].defdocstringfmt);

            switch ((yyvsp[0].defdocstringfmt).token)
            {
            case TK_NAME: (yyval.defdocstringfmt).name = (yyvsp[0].defdocstringfmt).name; break;
            }
        }
#line 2697 "sipgen\\parser.c"
    break;

  case 61: /* defdocstringfmt_arg: TK_NAME '=' TK_STRING_VALUE  */
#line 690 "sipgen\\metasrc\\parser.y"
                                                    {
            (yyval.defdocstringfmt).token = TK_NAME;

            (yyval.defdocstringfmt).name = (yyvsp[0].text);
        }
#line 2707 "sipgen\\parser.c"
    break;

  case 62: /* defdocstringsig: TK_DEFDOCSTRSIG defdocstringsig_args  */
#line 697 "sipgen\\metasrc\\parser.y"
                                                      {
            if (notSkipping())
                currentModule->defdocstringsig = convertSignature((yyvsp[0].defdocstringsig).name);
        }
#line 2716 "sipgen\\parser.c"
    break;

  case 63: /* defdocstringsig_args: TK_STRING_VALUE  */
#line 703 "sipgen\\metasrc\\parser.y"
                                        {
            resetLexerState();

            (yyval.defdocstringsig).name = (yyvsp[0].text);
        }
#line 2726 "sipgen\\parser.c"
    break;

  case 64: /* defdocstringsig_args: '(' defdocstringsig_arg_list ')'  */
#line 708 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.defdocstringsig) = (yyvsp[-1].defdocstringsig);
        }
#line 2734 "sipgen\\parser.c"
    break;

  case 66: /* defdocstringsig_arg_list: defdocstringsig_arg_list ',' defdocstringsig_arg  */
#line 714 "sipgen\\metasrc\\parser.y"
                                                         {
            (yyval.defdocstringsig) = (yyvsp[-2].defdocstringsig);

            switch ((yyvsp[0].defdocstringsig).token)
            {
            case TK_NAME: (yyval.defdocstringsig).name = (yyvsp[0].defdocstringsig).name; break;
            }
        }
#line 2747 "sipgen\\parser.c"
    break;

  case 67: /* defdocstringsig_arg: TK_NAME '=' TK_STRING_VALUE  */
#line 724 "sipgen\\metasrc\\parser.y"
                                                    {
            (yyval.defdocstringsig).token = TK_NAME;

            (yyval.defdocstringsig).name = (yyvsp[0].text);
        }
#line 2757 "sipgen\\parser.c"
    break;

  case 68: /* defencoding: TK_DEFENCODING defencoding_args  */
#line 731 "sipgen\\metasrc\\parser.y"
                                                {
            if (notSkipping())
            {
                if ((currentModule->encoding = convertEncoding((yyvsp[0].defencoding).name)) == no_type)
                    yyerror("The %DefaultEncoding name must be one of \"ASCII\", \"Latin-1\", \"UTF-8\" or \"None\"");
            }
        }
#line 2769 "sipgen\\parser.c"
    break;

  case 69: /* defencoding_args: TK_STRING_VALUE  */
#line 740 "sipgen\\metasrc\\parser.y"
                                    {
            resetLexerState();

            (yyval.defencoding).name = (yyvsp[0].text);
        }
#line 2779 "sipgen\\parser.c"
    break;

  case 70: /* defencoding_args: '(' defencoding_arg_list ')'  */
#line 745 "sipgen\\metasrc\\parser.y"
                                     {
            (yyval.defencoding) = (yyvsp[-1].defencoding);
        }
#line 2787 "sipgen\\parser.c"
    break;

  case 72: /* defencoding_arg_list: defencoding_arg_list ',' defencoding_arg  */
#line 751 "sipgen\\metasrc\\parser.y"
                                                 {
            (yyval.defencoding) = (yyvsp[-2].defencoding);

            switch ((yyvsp[0].defencoding).token)
            {
            case TK_NAME: (yyval.defencoding).name = (yyvsp[0].defencoding).name; break;
            }
        }
#line 2800 "sipgen\\parser.c"
    break;

  case 73: /* defencoding_arg: TK_NAME '=' TK_STRING_VALUE  */
#line 761 "sipgen\\metasrc\\parser.y"
                                                {
            (yyval.defencoding).token = TK_NAME;

            (yyval.defencoding).name = (yyvsp[0].text);
        }
#line 2810 "sipgen\\parser.c"
    break;

  case 74: /* plugin: TK_PLUGIN plugin_args  */
#line 768 "sipgen\\metasrc\\parser.y"
                                  {
            /*
             * Note that %Plugin is internal in SIP v4.  The current thinking
             * is that it won't be needed for SIP v5.
             */

            if (notSkipping())
                appendString(&currentSpec->plugins, (yyvsp[0].plugin).name);
        }
#line 2824 "sipgen\\parser.c"
    break;

  case 75: /* plugin_args: TK_NAME_VALUE  */
#line 779 "sipgen\\metasrc\\parser.y"
                              {
            resetLexerState();

            (yyval.plugin).name = (yyvsp[0].text);
        }
#line 2834 "sipgen\\parser.c"
    break;

  case 76: /* plugin_args: '(' plugin_arg_list ')'  */
#line 784 "sipgen\\metasrc\\parser.y"
                                {
            (yyval.plugin) = (yyvsp[-1].plugin);
        }
#line 2842 "sipgen\\parser.c"
    break;

  case 78: /* plugin_arg_list: plugin_arg_list ',' plugin_arg  */
#line 790 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.plugin) = (yyvsp[-2].plugin);

            switch ((yyvsp[0].plugin).token)
            {
            case TK_NAME: (yyval.plugin).name = (yyvsp[0].plugin).name; break;
            }
        }
#line 2855 "sipgen\\parser.c"
    break;

  case 79: /* plugin_arg: TK_NAME '=' TK_NAME_VALUE  */
#line 800 "sipgen\\metasrc\\parser.y"
                                      {
            (yyval.plugin).token = TK_NAME;

            (yyval.plugin).name = (yyvsp[0].text);
        }
#line 2865 "sipgen\\parser.c"
    break;

  case 80: /* virterrorhandler: TK_VIRTERRORHANDLER veh_args codeblock  */
#line 807 "sipgen\\metasrc\\parser.y"
                                                           {
            if ((yyvsp[-1].veh).name == NULL)
                yyerror("%VirtualErrorHandler must have a 'name' argument");

            if (notSkipping())
            {
                virtErrorHandler *veh, **tailp;

                /* Check there isn't already a handler with the same name. */
                for (tailp = &currentSpec->errorhandlers; (veh = *tailp) != NULL; tailp = &veh->next)
                    if (strcmp(veh->name, (yyvsp[-1].veh).name) == 0)
                        break;

                if (veh != NULL)
                    yyerror("A virtual error handler with that name has already been defined");

                veh = sipMalloc(sizeof (virtErrorHandler));

                veh->name = (yyvsp[-1].veh).name;
                appendCodeBlock(&veh->code, (yyvsp[0].codeb));
                veh->mod = currentModule;
                veh->index = -1;
                veh->next = NULL;

                *tailp = veh;
            }
        }
#line 2897 "sipgen\\parser.c"
    break;

  case 81: /* veh_args: TK_NAME_VALUE  */
#line 836 "sipgen\\metasrc\\parser.y"
                           {
            resetLexerState();

            (yyval.veh).name = (yyvsp[0].text);
        }
#line 2907 "sipgen\\parser.c"
    break;

  case 82: /* veh_args: '(' veh_arg_list ')'  */
#line 841 "sipgen\\metasrc\\parser.y"
                             {
            (yyval.veh) = (yyvsp[-1].veh);
        }
#line 2915 "sipgen\\parser.c"
    break;

  case 84: /* veh_arg_list: veh_arg_list ',' veh_arg  */
#line 847 "sipgen\\metasrc\\parser.y"
                                 {
            (yyval.veh) = (yyvsp[-2].veh);

            switch ((yyvsp[0].veh).token)
            {
            case TK_NAME: (yyval.veh).name = (yyvsp[0].veh).name; break;
            }
        }
#line 2928 "sipgen\\parser.c"
    break;

  case 85: /* veh_arg: TK_NAME '=' TK_NAME_VALUE  */
#line 857 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.veh).token = TK_NAME;

            (yyval.veh).name = (yyvsp[0].text);
        }
#line 2938 "sipgen\\parser.c"
    break;

  case 86: /* api: TK_API api_args  */
#line 864 "sipgen\\metasrc\\parser.y"
                        {
            if (notSkipping())
            {
                apiVersionRangeDef *avd;

                if (findAPI(currentSpec, (yyvsp[0].api).name) != NULL)
                    yyerror("The API name in the %API directive has already been defined");

                if ((yyvsp[0].api).version < 1)
                    yyerror("The version number in the %API directive must be greater than or equal to 1");

                avd = sipMalloc(sizeof (apiVersionRangeDef));

                avd->api_name = cacheName(currentSpec, (yyvsp[0].api).name);
                avd->from = (yyvsp[0].api).version;
                avd->to = -1;

                avd->next = currentModule->api_versions;
                currentModule->api_versions = avd;

                if (inMainModule())
                    setIsUsedName(avd->api_name);
            }
        }
#line 2967 "sipgen\\parser.c"
    break;

  case 87: /* api_args: TK_NAME_VALUE TK_NUMBER_VALUE  */
#line 890 "sipgen\\metasrc\\parser.y"
                                          {
            resetLexerState();

            deprecated("%API name and version number should be specified using the 'name' and 'version' arguments");

            (yyval.api).name = (yyvsp[-1].text);
            (yyval.api).version = (yyvsp[0].number);
        }
#line 2980 "sipgen\\parser.c"
    break;

  case 88: /* api_args: '(' api_arg_list ')'  */
#line 898 "sipgen\\metasrc\\parser.y"
                             {
            (yyval.api) = (yyvsp[-1].api);
        }
#line 2988 "sipgen\\parser.c"
    break;

  case 90: /* api_arg_list: api_arg_list ',' api_arg  */
#line 904 "sipgen\\metasrc\\parser.y"
                                 {
            (yyval.api) = (yyvsp[-2].api);

            switch ((yyvsp[0].api).token)
            {
            case TK_NAME: (yyval.api).name = (yyvsp[0].api).name; break;
            case TK_VERSION: (yyval.api).version = (yyvsp[0].api).version; break;
            }
        }
#line 3002 "sipgen\\parser.c"
    break;

  case 91: /* api_arg: TK_NAME '=' name_or_string  */
#line 915 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.api).token = TK_NAME;

            (yyval.api).name = (yyvsp[0].text);
            (yyval.api).version = 0;
        }
#line 3013 "sipgen\\parser.c"
    break;

  case 92: /* api_arg: TK_VERSION '=' TK_NUMBER_VALUE  */
#line 921 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.api).token = TK_VERSION;

            (yyval.api).name = NULL;
            (yyval.api).version = (yyvsp[0].number);
        }
#line 3024 "sipgen\\parser.c"
    break;

  case 93: /* exception: TK_EXCEPTION scopedname baseexception optflags exception_body  */
#line 929 "sipgen\\metasrc\\parser.y"
                                                                          {
            if (notSkipping())
            {
                static const char *annos[] = {
                    "Default",
                    "PyName",
                    NULL
                };

                exceptionDef *xd;
                const char *pyname;

                checkAnnos(&(yyvsp[-1].optflags), annos);

                if (currentSpec->genc)
                    yyerror("%Exception not allowed in a C module");

                if ((yyvsp[0].exception).raise_code == NULL)
                    yyerror("%Exception must have a %RaiseCode sub-directive");

                pyname = getPythonName(currentModule, &(yyvsp[-1].optflags), scopedNameTail((yyvsp[-3].scpvalp)));

                checkAttributes(currentSpec, currentModule, NULL, NULL,
                        pyname, FALSE);

                xd = findException(currentSpec, (yyvsp[-3].scpvalp), TRUE);

                if (xd->cd != NULL)
                    yyerror("%Exception name has already been seen as a class name - it must be defined before being used");

                if (xd->iff->module != NULL)
                    yyerror("The %Exception has already been defined");

                /* Complete the definition. */
                xd->iff->module = currentModule;
                appendCodeBlock(&xd->iff->hdrcode, (yyvsp[0].exception).type_header_code);
                xd->pyname = pyname;
                xd->bibase = (yyvsp[-2].exceptionbase).bibase;
                xd->base = (yyvsp[-2].exceptionbase).base;
                appendCodeBlock(&xd->raisecode, (yyvsp[0].exception).raise_code);

                if (getOptFlag(&(yyvsp[-1].optflags), "Default", bool_flag) != NULL)
                    currentModule->defexception = xd;
            }
        }
#line 3074 "sipgen\\parser.c"
    break;

  case 94: /* baseexception: %empty  */
#line 976 "sipgen\\metasrc\\parser.y"
                {
            (yyval.exceptionbase).bibase = NULL;
            (yyval.exceptionbase).base = NULL;
        }
#line 3083 "sipgen\\parser.c"
    break;

  case 95: /* baseexception: '(' scopedname ')'  */
#line 980 "sipgen\\metasrc\\parser.y"
                           {
            exceptionDef *xd;

            (yyval.exceptionbase).bibase = NULL;
            (yyval.exceptionbase).base = NULL;

            /* See if it is a defined exception. */
            for (xd = currentSpec->exceptions; xd != NULL; xd = xd->next)
                if (compareScopedNames(xd->iff->fqcname, (yyvsp[-1].scpvalp)) == 0)
                {
                    (yyval.exceptionbase).base = xd;
                    break;
                }

            if (xd == NULL && (yyvsp[-1].scpvalp)->next == NULL && strncmp((yyvsp[-1].scpvalp)->name, "SIP_", 4) == 0)
            {
                /* See if it is a builtin exception. */

                static char *builtins[] = {
                    "BaseException",
                    "Exception",
                    "StopIteration",
                    "GeneratorExit",
                    "ArithmeticError",
                    "LookupError",
                    "StandardError",                /* Python v2. */

                    "AssertionError",
                    "AttributeError",
                    "BufferError",
                    "EOFError",
                    "FloatingPointError",
                    "OSError",
                    "ImportError",
                    "IndexError",
                    "KeyError",
                    "KeyboardInterrupt",
                    "MemoryError",
                    "NameError",
                    "OverflowError",
                    "RuntimeError",
                    "NotImplementedError",
                    "SyntaxError",
                    "IndentationError",
                    "TabError",
                    "ReferenceError",
                    "SystemError",
                    "SystemExit",
                    "TypeError",
                    "UnboundLocalError",
                    "UnicodeError",
                    "UnicodeEncodeError",
                    "UnicodeDecodeError",
                    "UnicodeTranslateError",
                    "ValueError",
                    "ZeroDivisionError",
                    "EnvironmentError",             /* Python v2. */
                    "IOError",                      /* Python v2. */
                    "WindowsError",                 /* Python v2. */
                    "VMSError",                     /* Python v2. */

                    "BlockingIOError",
                    "BrokenPipeError",
                    "ChildProcessError",
                    "ConnectionError",
                    "ConnectionAbortedError",
                    "ConnectionRefusedError",
                    "ConnectionResetError",
                    "FileExistsError",
                    "FileNotFoundError",
                    "InterruptedError",
                    "IsADirectoryError",
                    "NotADirectoryError",
                    "PermissionError",
                    "ProcessLookupError",
                    "TimeoutError",

                    "Warning",
                    "UserWarning",
                    "DeprecationWarning",
                    "PendingDeprecationWarning",
                    "SyntaxWarning",
                    "RuntimeWarning",
                    "FutureWarning",
                    "ImportWarning",
                    "UnicodeWarning",
                    "BytesWarning",
                    "ResourceWarning",

                    NULL
                };

                char **cp;

                for (cp = builtins; *cp != NULL; ++cp)
                    if (strcmp((yyvsp[-1].scpvalp)->name + 4, *cp) == 0)
                    {
                        (yyval.exceptionbase).bibase = *cp;
                        break;
                    }
            }

            if ((yyval.exceptionbase).bibase == NULL && (yyval.exceptionbase).base == NULL)
                yyerror("Unknown exception base type");
        }
#line 3193 "sipgen\\parser.c"
    break;

  case 96: /* exception_body: '{' exception_body_directives '}' ';'  */
#line 1087 "sipgen\\metasrc\\parser.y"
                                                      {
            (yyval.exception) = (yyvsp[-2].exception);
        }
#line 3201 "sipgen\\parser.c"
    break;

  case 98: /* exception_body_directives: exception_body_directives exception_body_directive  */
#line 1093 "sipgen\\metasrc\\parser.y"
                                                           {
            (yyval.exception) = (yyvsp[-1].exception);

            switch ((yyvsp[0].exception).token)
            {
            case TK_RAISECODE: (yyval.exception).raise_code = (yyvsp[0].exception).raise_code; break;
            case TK_TYPEHEADERCODE: (yyval.exception).type_header_code = (yyvsp[0].exception).type_header_code; break;
            }
        }
#line 3215 "sipgen\\parser.c"
    break;

  case 99: /* exception_body_directive: ifstart  */
#line 1104 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.exception).token = TK_IF;
        }
#line 3223 "sipgen\\parser.c"
    break;

  case 100: /* exception_body_directive: ifend  */
#line 1107 "sipgen\\metasrc\\parser.y"
              {
            (yyval.exception).token = TK_END;
        }
#line 3231 "sipgen\\parser.c"
    break;

  case 101: /* exception_body_directive: raisecode  */
#line 1110 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                (yyval.exception).token = TK_RAISECODE;
                (yyval.exception).raise_code = (yyvsp[0].codeb);
            }
            else
            {
                (yyval.exception).token = 0;
                (yyval.exception).raise_code = NULL;
            }

            (yyval.exception).type_header_code = NULL;
        }
#line 3250 "sipgen\\parser.c"
    break;

  case 102: /* exception_body_directive: typehdrcode  */
#line 1124 "sipgen\\metasrc\\parser.y"
                    {
            if (notSkipping())
            {
                (yyval.exception).token = TK_TYPEHEADERCODE;
                (yyval.exception).type_header_code = (yyvsp[0].codeb);
            }
            else
            {
                (yyval.exception).token = 0;
                (yyval.exception).type_header_code = NULL;
            }

            (yyval.exception).raise_code = NULL;
        }
#line 3269 "sipgen\\parser.c"
    break;

  case 103: /* raisecode: TK_RAISECODE codeblock  */
#line 1140 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 3277 "sipgen\\parser.c"
    break;

  case 104: /* $@2: %empty  */
#line 1145 "sipgen\\metasrc\\parser.y"
                                            {
            if (notSkipping())
            {
                static const char *annos[] = {
                    "AllowNone",
                    "API",
                    "DocType",
                    "NoRelease",
                    "PyName",
                    "TypeHint",
                    "TypeHintIn",
                    "TypeHintOut",
                    "TypeHintValue",
                    NULL
                };

                checkAnnos(&(yyvsp[0].optflags), annos);

                currentMappedType = newMappedType(currentSpec, &(yyvsp[-1].memArg), &(yyvsp[0].optflags));
            }
        }
#line 3303 "sipgen\\parser.c"
    break;

  case 106: /* $@3: %empty  */
#line 1168 "sipgen\\metasrc\\parser.y"
                                                         {
            if (notSkipping())
            {
                static const char *annos[] = {
                    "AllowNone",
                    "DocType",
                    "NoRelease",
                    "TypeHint",
                    "TypeHintIn",
                    "TypeHintOut",
                    "TypeHintValue",
                    NULL
                };

                int a;
                mappedTypeTmplDef *mtt;
                ifaceFileDef *iff;

                checkAnnos(&(yyvsp[0].optflags), annos);

                if (currentSpec->genc)
                    yyerror("%MappedType templates not allowed in a C module");

                /*
                 * Check the template arguments are basic types or simple
                 * names.
                 */
                for (a = 0; a < (yyvsp[-3].signature).nrArgs; ++a)
                {
                    argDef *ad = &(yyvsp[-3].signature).args[a];

                    if (ad->atype == defined_type && ad->u.snd->next != NULL)
                        yyerror("%MappedType template arguments must be simple names");
                }

                if ((yyvsp[-1].memArg).atype != template_type)
                    yyerror("%MappedType template must map a template type");

                (yyvsp[-1].memArg).u.td->fqname  = fullyQualifiedName((yyvsp[-1].memArg).u.td->fqname);

                /* Check a template hasn't already been provided. */
                for (mtt = currentSpec->mappedtypetemplates; mtt != NULL; mtt = mtt->next)
                    if (compareScopedNames(mtt->mt->type.u.td->fqname, (yyvsp[-1].memArg).u.td->fqname ) == 0 && sameTemplateSignature(&mtt->mt->type.u.td->types, &(yyvsp[-1].memArg).u.td->types, TRUE))
                        yyerror("%MappedType template for this type has already been defined");

                (yyvsp[-1].memArg).nrderefs = 0;
                (yyvsp[-1].memArg).argflags = 0;

                mtt = sipMalloc(sizeof (mappedTypeTmplDef));

                mtt->sig = (yyvsp[-3].signature);
                mtt->mt = allocMappedType(currentSpec, &(yyvsp[-1].memArg));
                mappedTypeAnnos(mtt->mt, &(yyvsp[0].optflags));
                mtt->next = currentSpec->mappedtypetemplates;

                currentSpec->mappedtypetemplates = mtt;

                currentMappedType = mtt->mt;

                /* Create a dummy interface file. */
                iff = sipMalloc(sizeof (ifaceFileDef));
                iff->hdrcode = NULL;
                mtt->mt->iff = iff;
            }
        }
#line 3373 "sipgen\\parser.c"
    break;

  case 108: /* mtdefinition: '{' mtbody '}' ';'  */
#line 1235 "sipgen\\metasrc\\parser.y"
                                   {
            if (notSkipping())
            {
                if (currentMappedType->convfromcode == NULL)
                    yyerror("%MappedType must have a %ConvertFromTypeCode directive");

                if (currentMappedType->convtocode == NULL)
                    yyerror("%MappedType must have a %ConvertToTypeCode directive");

                currentMappedType = NULL;
            }
        }
#line 3390 "sipgen\\parser.c"
    break;

  case 113: /* mtline: typehdrcode  */
#line 1255 "sipgen\\metasrc\\parser.y"
                    {
            if (notSkipping())
                appendCodeBlock(&currentMappedType->iff->hdrcode, (yyvsp[0].codeb));
        }
#line 3399 "sipgen\\parser.c"
    break;

  case 114: /* mtline: typecode  */
#line 1259 "sipgen\\metasrc\\parser.y"
                 {
            if (notSkipping())
                appendCodeBlock(&currentMappedType->typecode, (yyvsp[0].codeb));
        }
#line 3408 "sipgen\\parser.c"
    break;

  case 115: /* mtline: TK_FROMTYPE codeblock  */
#line 1263 "sipgen\\metasrc\\parser.y"
                              {
            if (notSkipping())
            {
                if (currentMappedType->convfromcode != NULL)
                    yyerror("%MappedType has more than one %ConvertFromTypeCode directive");

                appendCodeBlock(&currentMappedType->convfromcode, (yyvsp[0].codeb));
            }
        }
#line 3422 "sipgen\\parser.c"
    break;

  case 116: /* mtline: TK_TOTYPE codeblock  */
#line 1272 "sipgen\\metasrc\\parser.y"
                            {
            if (notSkipping())
            {
                if (currentMappedType->convtocode != NULL)
                    yyerror("%MappedType has more than one %ConvertToTypeCode directive");

                appendCodeBlock(&currentMappedType->convtocode, (yyvsp[0].codeb));
            }
        }
#line 3436 "sipgen\\parser.c"
    break;

  case 117: /* mtline: instancecode  */
#line 1281 "sipgen\\metasrc\\parser.y"
                     {
            if (notSkipping())
            {
                if (currentMappedType->instancecode != NULL)
                    yyerror("%MappedType has more than one %InstanceCode directive");

                appendCodeBlock(&currentMappedType->instancecode, (yyvsp[0].codeb));
            }
        }
#line 3450 "sipgen\\parser.c"
    break;

  case 120: /* mtfunction: TK_STATIC cpptype TK_NAME_VALUE '(' arglist ')' optconst optexceptions optflags optsig ';' optdocstring premethodcode methodcode  */
#line 1294 "sipgen\\metasrc\\parser.y"
                                                                                                                                             {
            if (notSkipping())
            {
                applyTypeFlags(currentModule, &(yyvsp[-12].memArg), &(yyvsp[-5].optflags));

                (yyvsp[-9].signature).result = (yyvsp[-12].memArg);

                newFunction(currentSpec, currentModule, NULL, NULL,
                        currentMappedType, 0, TRUE, FALSE, FALSE, FALSE, (yyvsp[-11].text),
                        &(yyvsp[-9].signature), (yyvsp[-7].number), FALSE, &(yyvsp[-5].optflags), (yyvsp[0].codeb), NULL, NULL, (yyvsp[-6].throwlist), (yyvsp[-4].optsignature), (yyvsp[-2].docstr),
                        FALSE, (yyvsp[-1].codeb));
            }
        }
#line 3468 "sipgen\\parser.c"
    break;

  case 121: /* $@4: %empty  */
#line 1309 "sipgen\\metasrc\\parser.y"
                                       {
            if (currentSpec -> genc)
                yyerror("namespace definition not allowed in a C module");

            if (notSkipping())
            {
                classDef *ns, *c_scope;
                ifaceFileDef *scope;

                if ((c_scope = currentScope()) != NULL)
                    scope = c_scope->iff;
                else
                    scope = NULL;

                ns = newClass(currentSpec, namespace_iface, NULL,
                        text2scopedName(scope, (yyvsp[0].text)), NULL, NULL, NULL, NULL);

                pushScope(ns);

                sectionFlags = 0;
            }
        }
#line 3495 "sipgen\\parser.c"
    break;

  case 122: /* namespace: TK_NAMESPACE TK_NAME_VALUE $@4 optnsbody ';'  */
#line 1330 "sipgen\\metasrc\\parser.y"
                        {
            if (notSkipping())
            {
                if (inMainModule())
                {
                    classDef *ns = currentScope();

                    setIsUsedName(ns->iff->name);
                    setIsUsedName(ns->pyname);
                }

                popScope();
            }
        }
#line 3514 "sipgen\\parser.c"
    break;

  case 127: /* $@5: %empty  */
#line 1354 "sipgen\\metasrc\\parser.y"
                         {
            if (notSkipping())
            {
                qualDef *qd;

                for (qd = currentModule->qualifiers; qd != NULL; qd = qd->next)
                    if (qd->qtype == platform_qualifier)
                        yyerror("%Platforms has already been defined for this module");
            }
        }
#line 3529 "sipgen\\parser.c"
    break;

  case 128: /* platforms: TK_PLATFORMS $@5 '{' platformlist '}'  */
#line 1364 "sipgen\\metasrc\\parser.y"
                             {
            if (notSkipping())
            {
                qualDef *qd;
                int nrneeded;

                /* Check that exactly one platform in the set was requested. */
                nrneeded = 0;

                for (qd = currentModule->qualifiers; qd != NULL; qd = qd->next)
                    if (qd->qtype == platform_qualifier && selectedQualifier(neededQualifiers, qd))
                        ++nrneeded;

                if (nrneeded > 1)
                    yyerror("No more than one of these %Platforms must be specified with the -t flag");
            }
        }
#line 3551 "sipgen\\parser.c"
    break;

  case 131: /* platform: TK_NAME_VALUE  */
#line 1387 "sipgen\\metasrc\\parser.y"
                          {
            newQualifier(currentModule, -1, -1, notSkipping(), (yyvsp[0].text),
                    platform_qualifier);
        }
#line 3560 "sipgen\\parser.c"
    break;

  case 132: /* feature: TK_FEATURE feature_args  */
#line 1393 "sipgen\\metasrc\\parser.y"
                                    {
            newQualifier(currentModule, -1, -1, notSkipping(), (yyvsp[0].feature).name,
                    feature_qualifier);
        }
#line 3569 "sipgen\\parser.c"
    break;

  case 133: /* feature_args: TK_NAME_VALUE  */
#line 1399 "sipgen\\metasrc\\parser.y"
                              {
            resetLexerState();

            (yyval.feature).name = (yyvsp[0].text);
        }
#line 3579 "sipgen\\parser.c"
    break;

  case 134: /* feature_args: '(' feature_arg_list ')'  */
#line 1404 "sipgen\\metasrc\\parser.y"
                                 {
            (yyval.feature) = (yyvsp[-1].feature);
        }
#line 3587 "sipgen\\parser.c"
    break;

  case 136: /* feature_arg_list: feature_arg_list ',' feature_arg  */
#line 1410 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.feature) = (yyvsp[-2].feature);

            switch ((yyvsp[0].feature).token)
            {
            case TK_NAME: (yyval.feature).name = (yyvsp[0].feature).name; break;
            }
        }
#line 3600 "sipgen\\parser.c"
    break;

  case 137: /* feature_arg: TK_NAME '=' name_or_string  */
#line 1420 "sipgen\\metasrc\\parser.y"
                                           {
            (yyval.feature).token = TK_NAME;

            (yyval.feature).name = (yyvsp[0].text);
        }
#line 3610 "sipgen\\parser.c"
    break;

  case 138: /* $@6: %empty  */
#line 1427 "sipgen\\metasrc\\parser.y"
                        {
            currentTimelineOrder = 0;
        }
#line 3618 "sipgen\\parser.c"
    break;

  case 139: /* timeline: TK_TIMELINE $@6 '{' qualifierlist '}'  */
#line 1430 "sipgen\\metasrc\\parser.y"
                              {
            if (notSkipping())
            {
                qualDef *qd;
                int nrneeded;

                /*
                 * Check that exactly one time slot in the set was requested.
                 */
                nrneeded = 0;

                for (qd = currentModule->qualifiers; qd != NULL; qd = qd->next)
                    if (qd->qtype == time_qualifier && selectedQualifier(neededQualifiers, qd))
                        ++nrneeded;

                if (nrneeded > 1)
                    yyerror("At most one of this %Timeline must be specified with the -t flag");

                currentModule->nrtimelines++;
            }
        }
#line 3644 "sipgen\\parser.c"
    break;

  case 142: /* qualifiername: TK_NAME_VALUE  */
#line 1457 "sipgen\\metasrc\\parser.y"
                              {
            newQualifier(currentModule, currentModule->nrtimelines,
                    currentTimelineOrder++, TRUE, (yyvsp[0].text), time_qualifier);
        }
#line 3653 "sipgen\\parser.c"
    break;

  case 143: /* $@7: %empty  */
#line 1463 "sipgen\\metasrc\\parser.y"
                      {
            currentPlatforms = NULL;
        }
#line 3661 "sipgen\\parser.c"
    break;

  case 144: /* ifstart: TK_IF '(' $@7 qualifiers ')'  */
#line 1465 "sipgen\\metasrc\\parser.y"
                         {
            if (stackPtr >= MAX_NESTED_IF)
                yyerror("Internal error: increase the value of MAX_NESTED_IF");

            /* Nested %Ifs are implicit logical ands. */

            if (stackPtr > 0)
                (yyvsp[-1].boolean) = ((yyvsp[-1].boolean) && skipStack[stackPtr - 1]);

            skipStack[stackPtr] = (yyvsp[-1].boolean);

            platformStack[stackPtr] = currentPlatforms;

            ++stackPtr;
        }
#line 3681 "sipgen\\parser.c"
    break;

  case 145: /* oredqualifiers: TK_NAME_VALUE  */
#line 1482 "sipgen\\metasrc\\parser.y"
                              {
            (yyval.boolean) = platOrFeature((yyvsp[0].text), FALSE);
        }
#line 3689 "sipgen\\parser.c"
    break;

  case 146: /* oredqualifiers: '!' TK_NAME_VALUE  */
#line 1485 "sipgen\\metasrc\\parser.y"
                          {
            (yyval.boolean) = platOrFeature((yyvsp[0].text), TRUE);
        }
#line 3697 "sipgen\\parser.c"
    break;

  case 147: /* oredqualifiers: oredqualifiers TK_LOGICAL_OR TK_NAME_VALUE  */
#line 1488 "sipgen\\metasrc\\parser.y"
                                                   {
            (yyval.boolean) = (platOrFeature((yyvsp[0].text), FALSE) || (yyvsp[-2].boolean));
        }
#line 3705 "sipgen\\parser.c"
    break;

  case 148: /* oredqualifiers: oredqualifiers TK_LOGICAL_OR '!' TK_NAME_VALUE  */
#line 1491 "sipgen\\metasrc\\parser.y"
                                                       {
            (yyval.boolean) = (platOrFeature((yyvsp[0].text), TRUE) || (yyvsp[-3].boolean));
        }
#line 3713 "sipgen\\parser.c"
    break;

  case 150: /* qualifiers: optname '-' optname  */
#line 1497 "sipgen\\metasrc\\parser.y"
                            {
            (yyval.boolean) = timePeriod((yyvsp[-2].text), (yyvsp[0].text));
        }
#line 3721 "sipgen\\parser.c"
    break;

  case 151: /* ifend: TK_END  */
#line 1502 "sipgen\\metasrc\\parser.y"
                   {
            if (stackPtr-- <= 0)
                yyerror("Too many %End directives");

            currentPlatforms = (stackPtr == 0 ? NULL : platformStack[stackPtr - 1]);
        }
#line 3732 "sipgen\\parser.c"
    break;

  case 152: /* license: TK_LICENSE license_args optflags  */
#line 1510 "sipgen\\metasrc\\parser.y"
                                             {
            optFlag *of;

            if ((yyvsp[0].optflags).nrFlags != 0)
                deprecated("%License annotations are deprecated, use arguments instead");

            if ((yyvsp[-1].license).type == NULL)
                if ((of = getOptFlag(&(yyvsp[0].optflags), "Type", string_flag)) != NULL)
                    (yyvsp[-1].license).type = of->fvalue.sval;

            if ((yyvsp[-1].license).licensee == NULL)
                if ((of = getOptFlag(&(yyvsp[0].optflags), "Licensee", string_flag)) != NULL)
                    (yyvsp[-1].license).licensee = of->fvalue.sval;

            if ((yyvsp[-1].license).signature == NULL)
                if ((of = getOptFlag(&(yyvsp[0].optflags), "Signature", string_flag)) != NULL)
                    (yyvsp[-1].license).signature = of->fvalue.sval;

            if ((yyvsp[-1].license).timestamp == NULL)
                if ((of = getOptFlag(&(yyvsp[0].optflags), "Timestamp", string_flag)) != NULL)
                    (yyvsp[-1].license).timestamp = of->fvalue.sval;

            if ((yyvsp[-1].license).type == NULL)
                yyerror("%License must have a 'type' argument");

            if (notSkipping())
            {
                currentModule->license = sipMalloc(sizeof (licenseDef));

                currentModule->license->type = (yyvsp[-1].license).type;
                currentModule->license->licensee = (yyvsp[-1].license).licensee;
                currentModule->license->sig = (yyvsp[-1].license).signature;
                currentModule->license->timestamp = (yyvsp[-1].license).timestamp;
            }
        }
#line 3772 "sipgen\\parser.c"
    break;

  case 153: /* license_args: %empty  */
#line 1547 "sipgen\\metasrc\\parser.y"
                {
            resetLexerState();

            (yyval.license).type = NULL;
            (yyval.license).licensee = NULL;
            (yyval.license).signature = NULL;
            (yyval.license).timestamp = NULL;
        }
#line 3785 "sipgen\\parser.c"
    break;

  case 154: /* license_args: TK_STRING_VALUE  */
#line 1555 "sipgen\\metasrc\\parser.y"
                        {
            (yyval.license).type = (yyvsp[0].text);
            (yyval.license).licensee = NULL;
            (yyval.license).signature = NULL;
            (yyval.license).timestamp = NULL;
        }
#line 3796 "sipgen\\parser.c"
    break;

  case 155: /* license_args: '(' license_arg_list ')'  */
#line 1561 "sipgen\\metasrc\\parser.y"
                                 {
            (yyval.license) = (yyvsp[-1].license);
        }
#line 3804 "sipgen\\parser.c"
    break;

  case 157: /* license_arg_list: license_arg_list ',' license_arg  */
#line 1567 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.license) = (yyvsp[-2].license);

            switch ((yyvsp[0].license).token)
            {
            case TK_TYPE: (yyval.license).type = (yyvsp[0].license).type; break;
            case TK_LICENSEE: (yyval.license).licensee = (yyvsp[0].license).licensee; break;
            case TK_SIGNATURE: (yyval.license).signature = (yyvsp[0].license).signature; break;
            case TK_TIMESTAMP: (yyval.license).timestamp = (yyvsp[0].license).timestamp; break;
            }
        }
#line 3820 "sipgen\\parser.c"
    break;

  case 158: /* license_arg: TK_TYPE '=' TK_STRING_VALUE  */
#line 1580 "sipgen\\metasrc\\parser.y"
                                            {
            (yyval.license).token = TK_NAME;

            (yyval.license).type = (yyvsp[0].text);
            (yyval.license).licensee = NULL;
            (yyval.license).signature = NULL;
            (yyval.license).timestamp = NULL;
        }
#line 3833 "sipgen\\parser.c"
    break;

  case 159: /* license_arg: TK_LICENSEE '=' TK_STRING_VALUE  */
#line 1588 "sipgen\\metasrc\\parser.y"
                                        {
            (yyval.license).token = TK_LICENSEE;

            (yyval.license).type = NULL;
            (yyval.license).licensee = (yyvsp[0].text);
            (yyval.license).signature = NULL;
            (yyval.license).timestamp = NULL;
        }
#line 3846 "sipgen\\parser.c"
    break;

  case 160: /* license_arg: TK_SIGNATURE '=' TK_STRING_VALUE  */
#line 1596 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.license).token = TK_SIGNATURE;

            (yyval.license).type = NULL;
            (yyval.license).licensee = NULL;
            (yyval.license).signature = (yyvsp[0].text);
            (yyval.license).timestamp = NULL;
        }
#line 3859 "sipgen\\parser.c"
    break;

  case 161: /* license_arg: TK_TIMESTAMP '=' TK_STRING_VALUE  */
#line 1604 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.license).token = TK_TIMESTAMP;

            (yyval.license).type = NULL;
            (yyval.license).licensee = NULL;
            (yyval.license).signature = NULL;
            (yyval.license).timestamp = (yyvsp[0].text);
        }
#line 3872 "sipgen\\parser.c"
    break;

  case 162: /* defmetatype: TK_DEFMETATYPE defmetatype_args  */
#line 1614 "sipgen\\metasrc\\parser.y"
                                                {
            if (notSkipping())
            {
                if (currentModule->defmetatype != NULL)
                    yyerror("%DefaultMetatype has already been defined for this module");

                currentModule->defmetatype = cacheName(currentSpec, (yyvsp[0].defmetatype).name);
            }
        }
#line 3886 "sipgen\\parser.c"
    break;

  case 163: /* defmetatype_args: dottedname  */
#line 1625 "sipgen\\metasrc\\parser.y"
                               {
            resetLexerState();

            (yyval.defmetatype).name = (yyvsp[0].text);
        }
#line 3896 "sipgen\\parser.c"
    break;

  case 164: /* defmetatype_args: '(' defmetatype_arg_list ')'  */
#line 1630 "sipgen\\metasrc\\parser.y"
                                     {
            (yyval.defmetatype) = (yyvsp[-1].defmetatype);
        }
#line 3904 "sipgen\\parser.c"
    break;

  case 166: /* defmetatype_arg_list: defmetatype_arg_list ',' defmetatype_arg  */
#line 1636 "sipgen\\metasrc\\parser.y"
                                                 {
            (yyval.defmetatype) = (yyvsp[-2].defmetatype);

            switch ((yyvsp[0].defmetatype).token)
            {
            case TK_NAME: (yyval.defmetatype).name = (yyvsp[0].defmetatype).name; break;
            }
        }
#line 3917 "sipgen\\parser.c"
    break;

  case 167: /* defmetatype_arg: TK_NAME '=' dottedname  */
#line 1646 "sipgen\\metasrc\\parser.y"
                                           {
            (yyval.defmetatype).token = TK_NAME;

            (yyval.defmetatype).name = (yyvsp[0].text);
        }
#line 3927 "sipgen\\parser.c"
    break;

  case 168: /* defsupertype: TK_DEFSUPERTYPE defsupertype_args  */
#line 1653 "sipgen\\metasrc\\parser.y"
                                                  {
            if (notSkipping())
            {
                if (currentModule->defsupertype != NULL)
                    yyerror("%DefaultSupertype has already been defined for this module");

                currentModule->defsupertype = cacheName(currentSpec, (yyvsp[0].defsupertype).name);
            }
        }
#line 3941 "sipgen\\parser.c"
    break;

  case 169: /* defsupertype_args: dottedname  */
#line 1664 "sipgen\\metasrc\\parser.y"
                               {
            resetLexerState();

            (yyval.defsupertype).name = (yyvsp[0].text);
        }
#line 3951 "sipgen\\parser.c"
    break;

  case 170: /* defsupertype_args: '(' defsupertype_arg_list ')'  */
#line 1669 "sipgen\\metasrc\\parser.y"
                                      {
            (yyval.defsupertype) = (yyvsp[-1].defsupertype);
        }
#line 3959 "sipgen\\parser.c"
    break;

  case 172: /* defsupertype_arg_list: defsupertype_arg_list ',' defsupertype_arg  */
#line 1675 "sipgen\\metasrc\\parser.y"
                                                   {
            (yyval.defsupertype) = (yyvsp[-2].defsupertype);

            switch ((yyvsp[0].defsupertype).token)
            {
            case TK_NAME: (yyval.defsupertype).name = (yyvsp[0].defsupertype).name; break;
            }
        }
#line 3972 "sipgen\\parser.c"
    break;

  case 173: /* defsupertype_arg: TK_NAME '=' dottedname  */
#line 1685 "sipgen\\metasrc\\parser.y"
                                           {
            (yyval.defsupertype).token = TK_NAME;

            (yyval.defsupertype).name = (yyvsp[0].text);
        }
#line 3982 "sipgen\\parser.c"
    break;

  case 174: /* hiddenns: TK_HIDE_NS hiddenns_args  */
#line 1692 "sipgen\\metasrc\\parser.y"
                                     {
            if (notSkipping())
            {
                classDef *ns;

                ns = newClass(currentSpec, namespace_iface, NULL,
                        fullyQualifiedName((yyvsp[0].hiddenns).name), NULL, NULL, NULL, NULL);
                setHiddenNamespace(ns);
            }
        }
#line 3997 "sipgen\\parser.c"
    break;

  case 175: /* hiddenns_args: scopedname  */
#line 1704 "sipgen\\metasrc\\parser.y"
                           {
            resetLexerState();

            (yyval.hiddenns).name = (yyvsp[0].scpvalp);
        }
#line 4007 "sipgen\\parser.c"
    break;

  case 176: /* hiddenns_args: '(' hiddenns_arg_list ')'  */
#line 1709 "sipgen\\metasrc\\parser.y"
                                  {
            (yyval.hiddenns) = (yyvsp[-1].hiddenns);
        }
#line 4015 "sipgen\\parser.c"
    break;

  case 178: /* hiddenns_arg_list: hiddenns_arg_list ',' hiddenns_arg  */
#line 1715 "sipgen\\metasrc\\parser.y"
                                           {
            (yyval.hiddenns) = (yyvsp[-2].hiddenns);

            switch ((yyvsp[0].hiddenns).token)
            {
            case TK_NAME: (yyval.hiddenns).name = (yyvsp[0].hiddenns).name; break;
            }
        }
#line 4028 "sipgen\\parser.c"
    break;

  case 179: /* hiddenns_arg: TK_NAME '=' scopedname  */
#line 1725 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.hiddenns).token = TK_NAME;

            (yyval.hiddenns).name = (yyvsp[0].scpvalp);
        }
#line 4038 "sipgen\\parser.c"
    break;

  case 180: /* consmodule: TK_CONSMODULE consmodule_args consmodule_body  */
#line 1732 "sipgen\\metasrc\\parser.y"
                                                          {
            deprecated("%ConsolidatedModule is deprecated and will not be supported by SIP v5");

            if (notSkipping())
            {
                /* Make sure this is the first mention of a module. */
                if (currentSpec->module != currentModule)
                    yyerror("A %ConsolidatedModule cannot be %Imported");

                if (currentModule->fullname != NULL)
                    yyerror("%ConsolidatedModule must appear before any %Module or %CModule directive");

                setModuleName(currentSpec, currentModule, (yyvsp[-1].consmodule).name);
                currentModule->docstring = (yyvsp[0].consmodule).docstring;

                setIsConsolidated(currentModule);
            }
        }
#line 4061 "sipgen\\parser.c"
    break;

  case 181: /* consmodule_args: dottedname  */
#line 1752 "sipgen\\metasrc\\parser.y"
                               {
            resetLexerState();

            (yyval.consmodule).name = (yyvsp[0].text);
        }
#line 4071 "sipgen\\parser.c"
    break;

  case 182: /* consmodule_args: '(' consmodule_arg_list ')'  */
#line 1757 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.consmodule) = (yyvsp[-1].consmodule);
        }
#line 4079 "sipgen\\parser.c"
    break;

  case 184: /* consmodule_arg_list: consmodule_arg_list ',' consmodule_arg  */
#line 1763 "sipgen\\metasrc\\parser.y"
                                               {
            (yyval.consmodule) = (yyvsp[-2].consmodule);

            switch ((yyvsp[0].consmodule).token)
            {
            case TK_NAME: (yyval.consmodule).name = (yyvsp[0].consmodule).name; break;
            }
        }
#line 4092 "sipgen\\parser.c"
    break;

  case 185: /* consmodule_arg: TK_NAME '=' dottedname  */
#line 1773 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.consmodule).token = TK_NAME;

            (yyval.consmodule).name = (yyvsp[0].text);
        }
#line 4102 "sipgen\\parser.c"
    break;

  case 186: /* consmodule_body: %empty  */
#line 1780 "sipgen\\metasrc\\parser.y"
                    {
            (yyval.consmodule).token = 0;
            (yyval.consmodule).docstring = NULL;
        }
#line 4111 "sipgen\\parser.c"
    break;

  case 187: /* consmodule_body: '{' consmodule_body_directives '}' ';'  */
#line 1784 "sipgen\\metasrc\\parser.y"
                                               {
            (yyval.consmodule) = (yyvsp[-2].consmodule);
        }
#line 4119 "sipgen\\parser.c"
    break;

  case 189: /* consmodule_body_directives: consmodule_body_directives consmodule_body_directive  */
#line 1790 "sipgen\\metasrc\\parser.y"
                                                             {
            (yyval.consmodule) = (yyvsp[-1].consmodule);

            switch ((yyvsp[0].consmodule).token)
            {
            case TK_DOCSTRING: (yyval.consmodule).docstring = (yyvsp[0].consmodule).docstring; break;
            }
        }
#line 4132 "sipgen\\parser.c"
    break;

  case 190: /* consmodule_body_directive: ifstart  */
#line 1800 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.consmodule).token = TK_IF;
        }
#line 4140 "sipgen\\parser.c"
    break;

  case 191: /* consmodule_body_directive: ifend  */
#line 1803 "sipgen\\metasrc\\parser.y"
              {
            (yyval.consmodule).token = TK_END;
        }
#line 4148 "sipgen\\parser.c"
    break;

  case 192: /* consmodule_body_directive: docstring  */
#line 1806 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                (yyval.consmodule).token = TK_DOCSTRING;
                (yyval.consmodule).docstring = (yyvsp[0].docstr);
            }
            else
            {
                (yyval.consmodule).token = 0;
                (yyval.consmodule).docstring = NULL;
            }
        }
#line 4165 "sipgen\\parser.c"
    break;

  case 193: /* compmodule: TK_COMPOMODULE compmodule_args compmodule_body  */
#line 1820 "sipgen\\metasrc\\parser.y"
                                                           {
            if (notSkipping())
            {
                /* Make sure this is the first mention of a module. */
                if (currentSpec->module != currentModule)
                    yyerror("A %CompositeModule cannot be %Imported");

                if (currentModule->fullname != NULL)
                    yyerror("%CompositeModule must appear before any %Module directive");

                setModuleName(currentSpec, currentModule, (yyvsp[-1].compmodule).name);
                currentModule->docstring = (yyvsp[0].compmodule).docstring;

                setIsComposite(currentModule);
            }
        }
#line 4186 "sipgen\\parser.c"
    break;

  case 194: /* compmodule_args: dottedname  */
#line 1838 "sipgen\\metasrc\\parser.y"
                               {
            resetLexerState();

            (yyval.compmodule).name = (yyvsp[0].text);
        }
#line 4196 "sipgen\\parser.c"
    break;

  case 195: /* compmodule_args: '(' compmodule_arg_list ')'  */
#line 1843 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.compmodule) = (yyvsp[-1].compmodule);
        }
#line 4204 "sipgen\\parser.c"
    break;

  case 197: /* compmodule_arg_list: compmodule_arg_list ',' compmodule_arg  */
#line 1849 "sipgen\\metasrc\\parser.y"
                                               {
            (yyval.compmodule) = (yyvsp[-2].compmodule);

            switch ((yyvsp[0].compmodule).token)
            {
            case TK_NAME: (yyval.compmodule).name = (yyvsp[0].compmodule).name; break;
            }
        }
#line 4217 "sipgen\\parser.c"
    break;

  case 198: /* compmodule_arg: TK_NAME '=' dottedname  */
#line 1859 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.compmodule).token = TK_NAME;

            (yyval.compmodule).name = (yyvsp[0].text);
        }
#line 4227 "sipgen\\parser.c"
    break;

  case 199: /* compmodule_body: %empty  */
#line 1866 "sipgen\\metasrc\\parser.y"
                    {
            (yyval.compmodule).token = 0;
            (yyval.compmodule).docstring = NULL;
        }
#line 4236 "sipgen\\parser.c"
    break;

  case 200: /* compmodule_body: '{' compmodule_body_directives '}' ';'  */
#line 1870 "sipgen\\metasrc\\parser.y"
                                               {
            (yyval.compmodule) = (yyvsp[-2].compmodule);
        }
#line 4244 "sipgen\\parser.c"
    break;

  case 202: /* compmodule_body_directives: compmodule_body_directives compmodule_body_directive  */
#line 1876 "sipgen\\metasrc\\parser.y"
                                                             {
            (yyval.compmodule) = (yyvsp[-1].compmodule);

            switch ((yyvsp[0].compmodule).token)
            {
            case TK_DOCSTRING: (yyval.compmodule).docstring = (yyvsp[0].compmodule).docstring; break;
            }
        }
#line 4257 "sipgen\\parser.c"
    break;

  case 203: /* compmodule_body_directive: ifstart  */
#line 1886 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.compmodule).token = TK_IF;
        }
#line 4265 "sipgen\\parser.c"
    break;

  case 204: /* compmodule_body_directive: ifend  */
#line 1889 "sipgen\\metasrc\\parser.y"
              {
            (yyval.compmodule).token = TK_END;
        }
#line 4273 "sipgen\\parser.c"
    break;

  case 205: /* compmodule_body_directive: docstring  */
#line 1892 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                (yyval.compmodule).token = TK_DOCSTRING;
                (yyval.compmodule).docstring = (yyvsp[0].docstr);
            }
            else
            {
                (yyval.compmodule).token = 0;
                (yyval.compmodule).docstring = NULL;
            }
        }
#line 4290 "sipgen\\parser.c"
    break;

  case 206: /* module: TK_MODULE module_args module_body  */
#line 1906 "sipgen\\metasrc\\parser.y"
                                          {
            if ((yyvsp[-1].module).name == NULL)
                yyerror("%Module must have a 'name' argument");

            if (notSkipping())
                currentModule = configureModule(currentSpec, currentModule,
                        currentContext.filename, (yyvsp[-1].module).name, (yyvsp[-1].module).c_module,
                        (yyvsp[-1].module).kwargs, (yyvsp[-1].module).use_arg_names, (yyvsp[-1].module).use_limited_api,
                        (yyvsp[-1].module).call_super_init, (yyvsp[-1].module).all_raise_py_exc,
                        (yyvsp[-1].module).def_error_handler, (yyvsp[0].module).docstring);
        }
#line 4306 "sipgen\\parser.c"
    break;

  case 207: /* module: TK_CMODULE dottedname optnumber  */
#line 1917 "sipgen\\metasrc\\parser.y"
                                        {
            deprecated("%CModule is deprecated, use %Module and the 'language' argument instead");

            if (notSkipping())
                currentModule = configureModule(currentSpec, currentModule,
                        currentContext.filename, (yyvsp[-1].text), TRUE, defaultKwArgs,
                        FALSE, FALSE, -1, FALSE, NULL, NULL);
        }
#line 4319 "sipgen\\parser.c"
    break;

  case 208: /* $@8: %empty  */
#line 1927 "sipgen\\metasrc\\parser.y"
                           {resetLexerState();}
#line 4325 "sipgen\\parser.c"
    break;

  case 209: /* module_args: dottedname $@8 optnumber  */
#line 1927 "sipgen\\metasrc\\parser.y"
                                                          {
            if ((yyvsp[0].number) >= 0)
                deprecated("%Module version number should be specified using the 'version' argument");

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = (yyvsp[-2].text);
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4343 "sipgen\\parser.c"
    break;

  case 210: /* module_args: '(' module_arg_list ')'  */
#line 1940 "sipgen\\metasrc\\parser.y"
                                {
            (yyval.module) = (yyvsp[-1].module);
        }
#line 4351 "sipgen\\parser.c"
    break;

  case 212: /* module_arg_list: module_arg_list ',' module_arg  */
#line 1946 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.module) = (yyvsp[-2].module);

            switch ((yyvsp[0].module).token)
            {
            case TK_KWARGS: (yyval.module).kwargs = (yyvsp[0].module).kwargs; break;
            case TK_LANGUAGE: (yyval.module).c_module = (yyvsp[0].module).c_module; break;
            case TK_NAME: (yyval.module).name = (yyvsp[0].module).name; break;
            case TK_USEARGNAMES: (yyval.module).use_arg_names = (yyvsp[0].module).use_arg_names; break;
            case TK_USELIMITEDAPI: (yyval.module).use_limited_api = (yyvsp[0].module).use_limited_api; break;
            case TK_ALLRAISEPYEXC: (yyval.module).all_raise_py_exc = (yyvsp[0].module).all_raise_py_exc; break;
            case TK_CALLSUPERINIT: (yyval.module).call_super_init = (yyvsp[0].module).call_super_init; break;
            case TK_DEFERRORHANDLER: (yyval.module).def_error_handler = (yyvsp[0].module).def_error_handler; break;
            }
        }
#line 4371 "sipgen\\parser.c"
    break;

  case 213: /* module_arg: TK_KWARGS '=' TK_STRING_VALUE  */
#line 1963 "sipgen\\metasrc\\parser.y"
                                          {
            (yyval.module).token = TK_KWARGS;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = convertKwArgs((yyvsp[0].text));
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4388 "sipgen\\parser.c"
    break;

  case 214: /* module_arg: TK_LANGUAGE '=' TK_STRING_VALUE  */
#line 1975 "sipgen\\metasrc\\parser.y"
                                        {
            (yyval.module).token = TK_LANGUAGE;

            if (strcmp((yyvsp[0].text), "C++") == 0)
                (yyval.module).c_module = FALSE;
            else if (strcmp((yyvsp[0].text), "C") == 0)
                (yyval.module).c_module = TRUE;
            else
                yyerror("%Module 'language' argument must be either \"C++\" or \"C\"");

            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4411 "sipgen\\parser.c"
    break;

  case 215: /* module_arg: TK_NAME '=' dottedname  */
#line 1993 "sipgen\\metasrc\\parser.y"
                               {
            (yyval.module).token = TK_NAME;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = (yyvsp[0].text);
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4428 "sipgen\\parser.c"
    break;

  case 216: /* module_arg: TK_USEARGNAMES '=' bool_value  */
#line 2005 "sipgen\\metasrc\\parser.y"
                                      {
            (yyval.module).token = TK_USEARGNAMES;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = (yyvsp[0].boolean);
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4445 "sipgen\\parser.c"
    break;

  case 217: /* module_arg: TK_USELIMITEDAPI '=' bool_value  */
#line 2017 "sipgen\\metasrc\\parser.y"
                                        {
            (yyval.module).token = TK_USELIMITEDAPI;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = (yyvsp[0].boolean);
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4462 "sipgen\\parser.c"
    break;

  case 218: /* module_arg: TK_ALLRAISEPYEXC '=' bool_value  */
#line 2029 "sipgen\\metasrc\\parser.y"
                                        {
            (yyval.module).token = TK_ALLRAISEPYEXC;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = (yyvsp[0].boolean);
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4479 "sipgen\\parser.c"
    break;

  case 219: /* module_arg: TK_CALLSUPERINIT '=' bool_value  */
#line 2041 "sipgen\\metasrc\\parser.y"
                                        {
            (yyval.module).token = TK_CALLSUPERINIT;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = (yyvsp[0].boolean);
            (yyval.module).def_error_handler = NULL;
        }
#line 4496 "sipgen\\parser.c"
    break;

  case 220: /* module_arg: TK_DEFERRORHANDLER '=' TK_NAME_VALUE  */
#line 2053 "sipgen\\metasrc\\parser.y"
                                             {
            (yyval.module).token = TK_DEFERRORHANDLER;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = (yyvsp[0].text);
        }
#line 4513 "sipgen\\parser.c"
    break;

  case 221: /* module_arg: TK_VERSION '=' TK_NUMBER_VALUE  */
#line 2065 "sipgen\\metasrc\\parser.y"
                                       {
            deprecated("%Module version numbers are deprecated and ignored");

            if ((yyvsp[0].number) < 0)
                yyerror("%Module 'version' argument cannot be negative");

            (yyval.module).token = TK_VERSION;

            (yyval.module).c_module = FALSE;
            (yyval.module).kwargs = defaultKwArgs;
            (yyval.module).name = NULL;
            (yyval.module).use_arg_names = FALSE;
            (yyval.module).use_limited_api = FALSE;
            (yyval.module).all_raise_py_exc = FALSE;
            (yyval.module).call_super_init = -1;
            (yyval.module).def_error_handler = NULL;
        }
#line 4535 "sipgen\\parser.c"
    break;

  case 222: /* module_body: %empty  */
#line 2084 "sipgen\\metasrc\\parser.y"
                {
            (yyval.module).token = 0;
            (yyval.module).docstring = NULL;
        }
#line 4544 "sipgen\\parser.c"
    break;

  case 223: /* module_body: '{' module_body_directives '}' ';'  */
#line 2088 "sipgen\\metasrc\\parser.y"
                                           {
            (yyval.module) = (yyvsp[-2].module);
        }
#line 4552 "sipgen\\parser.c"
    break;

  case 225: /* module_body_directives: module_body_directives module_body_directive  */
#line 2094 "sipgen\\metasrc\\parser.y"
                                                     {
            (yyval.module) = (yyvsp[-1].module);

            switch ((yyvsp[0].module).token)
            {
            case TK_DOCSTRING: (yyval.module).docstring = (yyvsp[0].module).docstring; break;
            }
        }
#line 4565 "sipgen\\parser.c"
    break;

  case 226: /* module_body_directive: ifstart  */
#line 2104 "sipgen\\metasrc\\parser.y"
                                {
            (yyval.module).token = TK_IF;
        }
#line 4573 "sipgen\\parser.c"
    break;

  case 227: /* module_body_directive: ifend  */
#line 2107 "sipgen\\metasrc\\parser.y"
              {
            (yyval.module).token = TK_END;
        }
#line 4581 "sipgen\\parser.c"
    break;

  case 228: /* module_body_directive: autopyname  */
#line 2110 "sipgen\\metasrc\\parser.y"
                   {
            (yyval.module).token = TK_AUTOPYNAME;
        }
#line 4589 "sipgen\\parser.c"
    break;

  case 229: /* module_body_directive: docstring  */
#line 2113 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                (yyval.module).token = TK_DOCSTRING;
                (yyval.module).docstring = (yyvsp[0].docstr);
            }
            else
            {
                (yyval.module).token = 0;
                (yyval.module).docstring = NULL;
            }
        }
#line 4606 "sipgen\\parser.c"
    break;

  case 231: /* dottedname: TK_PATH_VALUE  */
#line 2128 "sipgen\\metasrc\\parser.y"
                      {
            /*
             * The grammar design is a bit broken and this is the easiest way
             * to allow periods in names.
             */

            char *cp;

            for (cp = (yyvsp[0].text); *cp != '\0'; ++cp)
                if (*cp != '.' && *cp != '_' && !isalnum(*cp))
                    yyerror("Invalid character in name");

            (yyval.text) = (yyvsp[0].text);
        }
#line 4625 "sipgen\\parser.c"
    break;

  case 232: /* optnumber: %empty  */
#line 2144 "sipgen\\metasrc\\parser.y"
            {
            (yyval.number) = -1;
        }
#line 4633 "sipgen\\parser.c"
    break;

  case 234: /* include: TK_INCLUDE include_args  */
#line 2150 "sipgen\\metasrc\\parser.y"
                                    {
            if ((yyvsp[0].include).name == NULL)
                yyerror("%Include must have a 'name' argument");

            if (notSkipping())
                parseFile(NULL, (yyvsp[0].include).name, NULL, (yyvsp[0].include).optional);
        }
#line 4645 "sipgen\\parser.c"
    break;

  case 235: /* include_args: TK_PATH_VALUE  */
#line 2159 "sipgen\\metasrc\\parser.y"
                              {
            resetLexerState();

            (yyval.include).name = (yyvsp[0].text);
            (yyval.include).optional = FALSE;
        }
#line 4656 "sipgen\\parser.c"
    break;

  case 236: /* include_args: '(' include_arg_list ')'  */
#line 2165 "sipgen\\metasrc\\parser.y"
                                 {
            (yyval.include) = (yyvsp[-1].include);
        }
#line 4664 "sipgen\\parser.c"
    break;

  case 238: /* include_arg_list: include_arg_list ',' include_arg  */
#line 2171 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.include) = (yyvsp[-2].include);

            switch ((yyvsp[0].include).token)
            {
            case TK_NAME: (yyval.include).name = (yyvsp[0].include).name; break;
            case TK_OPTIONAL: (yyval.include).optional = (yyvsp[0].include).optional; break;
            }
        }
#line 4678 "sipgen\\parser.c"
    break;

  case 239: /* include_arg: TK_NAME '=' TK_PATH_VALUE  */
#line 2182 "sipgen\\metasrc\\parser.y"
                                          {
            (yyval.include).token = TK_NAME;

            (yyval.include).name = (yyvsp[0].text);
            (yyval.include).optional = FALSE;
        }
#line 4689 "sipgen\\parser.c"
    break;

  case 240: /* include_arg: TK_OPTIONAL '=' bool_value  */
#line 2188 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.include).token = TK_OPTIONAL;

            (yyval.include).name = NULL;
            (yyval.include).optional = (yyvsp[0].boolean);
        }
#line 4700 "sipgen\\parser.c"
    break;

  case 241: /* optinclude: TK_OPTINCLUDE TK_PATH_VALUE  */
#line 2196 "sipgen\\metasrc\\parser.y"
                                        {
            deprecated("%OptionalInclude is deprecated, use %Include and the 'optional' argument instead");

            if (notSkipping())
                parseFile(NULL, (yyvsp[0].text), NULL, TRUE);
        }
#line 4711 "sipgen\\parser.c"
    break;

  case 242: /* import: TK_IMPORT import_args  */
#line 2204 "sipgen\\metasrc\\parser.y"
                                  {
            if (notSkipping())
                newImport((yyvsp[0].import).name);
        }
#line 4720 "sipgen\\parser.c"
    break;

  case 243: /* import_args: TK_PATH_VALUE  */
#line 2210 "sipgen\\metasrc\\parser.y"
                              {
            resetLexerState();

            (yyval.import).name = (yyvsp[0].text);
        }
#line 4730 "sipgen\\parser.c"
    break;

  case 244: /* import_args: '(' import_arg_list ')'  */
#line 2215 "sipgen\\metasrc\\parser.y"
                                {
            (yyval.import) = (yyvsp[-1].import);
        }
#line 4738 "sipgen\\parser.c"
    break;

  case 246: /* import_arg_list: import_arg_list ',' import_arg  */
#line 2221 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.import) = (yyvsp[-2].import);

            switch ((yyvsp[0].import).token)
            {
            case TK_NAME: (yyval.import).name = (yyvsp[0].import).name; break;
            }
        }
#line 4751 "sipgen\\parser.c"
    break;

  case 247: /* import_arg: TK_NAME '=' TK_PATH_VALUE  */
#line 2231 "sipgen\\metasrc\\parser.y"
                                      {
            (yyval.import).token = TK_NAME;

            (yyval.import).name = (yyvsp[0].text);
        }
#line 4761 "sipgen\\parser.c"
    break;

  case 248: /* optaccesscode: %empty  */
#line 2238 "sipgen\\metasrc\\parser.y"
                {
            (yyval.codeb) = NULL;
        }
#line 4769 "sipgen\\parser.c"
    break;

  case 249: /* optaccesscode: TK_ACCESSCODE codeblock  */
#line 2241 "sipgen\\metasrc\\parser.y"
                                {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4777 "sipgen\\parser.c"
    break;

  case 250: /* optgetcode: %empty  */
#line 2246 "sipgen\\metasrc\\parser.y"
            {
            (yyval.codeb) = NULL;
        }
#line 4785 "sipgen\\parser.c"
    break;

  case 251: /* optgetcode: TK_GETCODE codeblock  */
#line 2249 "sipgen\\metasrc\\parser.y"
                             {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4793 "sipgen\\parser.c"
    break;

  case 252: /* optsetcode: %empty  */
#line 2254 "sipgen\\metasrc\\parser.y"
            {
            (yyval.codeb) = NULL;
        }
#line 4801 "sipgen\\parser.c"
    break;

  case 253: /* optsetcode: TK_SETCODE codeblock  */
#line 2257 "sipgen\\metasrc\\parser.y"
                             {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4809 "sipgen\\parser.c"
    break;

  case 254: /* copying: TK_COPYING codeblock  */
#line 2262 "sipgen\\metasrc\\parser.y"
                                 {
            if (notSkipping())
                appendCodeBlock(&currentModule->copying, (yyvsp[0].codeb));
        }
#line 4818 "sipgen\\parser.c"
    break;

  case 255: /* exphdrcode: TK_EXPHEADERCODE codeblock  */
#line 2268 "sipgen\\metasrc\\parser.y"
                                       {
            if (notSkipping())
                appendCodeBlock(&currentSpec->exphdrcode, (yyvsp[0].codeb));
        }
#line 4827 "sipgen\\parser.c"
    break;

  case 256: /* modhdrcode: TK_MODHEADERCODE codeblock  */
#line 2274 "sipgen\\metasrc\\parser.y"
                                       {
            if (notSkipping())
                appendCodeBlock(&currentModule->hdrcode, (yyvsp[0].codeb));
        }
#line 4836 "sipgen\\parser.c"
    break;

  case 257: /* typehdrcode: TK_TYPEHEADERCODE codeblock  */
#line 2280 "sipgen\\metasrc\\parser.y"
                                            {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4844 "sipgen\\parser.c"
    break;

  case 258: /* travcode: TK_TRAVERSECODE codeblock  */
#line 2285 "sipgen\\metasrc\\parser.y"
                                      {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4852 "sipgen\\parser.c"
    break;

  case 259: /* clearcode: TK_CLEARCODE codeblock  */
#line 2290 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4860 "sipgen\\parser.c"
    break;

  case 260: /* getbufcode: TK_GETBUFFERCODE codeblock  */
#line 2295 "sipgen\\metasrc\\parser.y"
                                       {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4868 "sipgen\\parser.c"
    break;

  case 261: /* releasebufcode: TK_RELEASEBUFFERCODE codeblock  */
#line 2300 "sipgen\\metasrc\\parser.y"
                                               {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4876 "sipgen\\parser.c"
    break;

  case 262: /* readbufcode: TK_READBUFFERCODE codeblock  */
#line 2305 "sipgen\\metasrc\\parser.y"
                                            {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4884 "sipgen\\parser.c"
    break;

  case 263: /* writebufcode: TK_WRITEBUFFERCODE codeblock  */
#line 2310 "sipgen\\metasrc\\parser.y"
                                             {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4892 "sipgen\\parser.c"
    break;

  case 264: /* segcountcode: TK_SEGCOUNTCODE codeblock  */
#line 2315 "sipgen\\metasrc\\parser.y"
                                          {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4900 "sipgen\\parser.c"
    break;

  case 265: /* charbufcode: TK_CHARBUFFERCODE codeblock  */
#line 2320 "sipgen\\metasrc\\parser.y"
                                            {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4908 "sipgen\\parser.c"
    break;

  case 266: /* instancecode: TK_INSTANCECODE codeblock  */
#line 2325 "sipgen\\metasrc\\parser.y"
                                          {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4916 "sipgen\\parser.c"
    break;

  case 267: /* picklecode: TK_PICKLECODE codeblock  */
#line 2330 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4924 "sipgen\\parser.c"
    break;

  case 268: /* finalcode: TK_FINALCODE codeblock  */
#line 2335 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4932 "sipgen\\parser.c"
    break;

  case 269: /* modcode: TK_MODCODE codeblock  */
#line 2340 "sipgen\\metasrc\\parser.y"
                                 {
            if (notSkipping())
                appendCodeBlock(&currentModule->cppcode, (yyvsp[0].codeb));
        }
#line 4941 "sipgen\\parser.c"
    break;

  case 270: /* typecode: TK_TYPECODE codeblock  */
#line 2346 "sipgen\\metasrc\\parser.y"
                                  {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 4949 "sipgen\\parser.c"
    break;

  case 271: /* preinitcode: TK_PREINITCODE codeblock  */
#line 2351 "sipgen\\metasrc\\parser.y"
                                         {
            if (notSkipping())
                appendCodeBlock(&currentModule->preinitcode, (yyvsp[0].codeb));
        }
#line 4958 "sipgen\\parser.c"
    break;

  case 272: /* initcode: TK_INITCODE codeblock  */
#line 2357 "sipgen\\metasrc\\parser.y"
                                  {
            if (notSkipping())
                appendCodeBlock(&currentModule->initcode, (yyvsp[0].codeb));
        }
#line 4967 "sipgen\\parser.c"
    break;

  case 273: /* postinitcode: TK_POSTINITCODE codeblock  */
#line 2363 "sipgen\\metasrc\\parser.y"
                                          {
            if (notSkipping())
                appendCodeBlock(&currentModule->postinitcode, (yyvsp[0].codeb));
        }
#line 4976 "sipgen\\parser.c"
    break;

  case 274: /* unitcode: TK_UNITCODE codeblock  */
#line 2369 "sipgen\\metasrc\\parser.y"
                                  {
            if (notSkipping())
                appendCodeBlock(&currentModule->unitcode, (yyvsp[0].codeb));
        }
#line 4985 "sipgen\\parser.c"
    break;

  case 275: /* unitpostinccode: TK_UNITPOSTINCLUDECODE codeblock  */
#line 2375 "sipgen\\metasrc\\parser.y"
                                                     {
            if (notSkipping())
                appendCodeBlock(&currentModule->unitpostinccode, (yyvsp[0].codeb));
        }
#line 4994 "sipgen\\parser.c"
    break;

  case 276: /* prepycode: TK_PREPYCODE codeblock  */
#line 2381 "sipgen\\metasrc\\parser.y"
                                   {
            /* Deprecated. */
        }
#line 5002 "sipgen\\parser.c"
    break;

  case 277: /* exptypehintcode: TK_EXPTYPEHINTCODE codeblock  */
#line 2386 "sipgen\\metasrc\\parser.y"
                                              {
            if (notSkipping() && !inMainModule())
                appendCodeBlock(&currentSpec->exptypehintcode, (yyvsp[0].codeb));
        }
#line 5011 "sipgen\\parser.c"
    break;

  case 278: /* modtypehintcode: TK_TYPEHINTCODE codeblock  */
#line 2392 "sipgen\\metasrc\\parser.y"
                                           {
            if (notSkipping())
                appendCodeBlock(&currentModule->typehintcode, (yyvsp[0].codeb));
        }
#line 5020 "sipgen\\parser.c"
    break;

  case 279: /* classtypehintcode: TK_TYPEHINTCODE codeblock  */
#line 2398 "sipgen\\metasrc\\parser.y"
                                             {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 5028 "sipgen\\parser.c"
    break;

  case 280: /* doc: TK_DOC codeblock  */
#line 2403 "sipgen\\metasrc\\parser.y"
                             {
            if (notSkipping() && inMainModule())
                appendCodeBlock(&currentSpec->docs, (yyvsp[0].codeb));
        }
#line 5037 "sipgen\\parser.c"
    break;

  case 281: /* exporteddoc: TK_EXPORTEDDOC codeblock  */
#line 2409 "sipgen\\metasrc\\parser.y"
                                         {
            if (notSkipping())
                appendCodeBlock(&currentSpec->docs, (yyvsp[0].codeb));
        }
#line 5046 "sipgen\\parser.c"
    break;

  case 282: /* autopyname: TK_AUTOPYNAME autopyname_args  */
#line 2415 "sipgen\\metasrc\\parser.y"
                                          {
            if (notSkipping())
                addAutoPyName(currentModule, (yyvsp[0].autopyname).remove_leading);
        }
#line 5055 "sipgen\\parser.c"
    break;

  case 283: /* autopyname_args: '(' autopyname_arg_list ')'  */
#line 2421 "sipgen\\metasrc\\parser.y"
                                                {
            (yyval.autopyname) = (yyvsp[-1].autopyname);
        }
#line 5063 "sipgen\\parser.c"
    break;

  case 285: /* autopyname_arg_list: autopyname_arg_list ',' autopyname_arg  */
#line 2427 "sipgen\\metasrc\\parser.y"
                                               {
            (yyval.autopyname) = (yyvsp[-2].autopyname);

            switch ((yyvsp[0].autopyname).token)
            {
            case TK_REMOVELEADING: (yyval.autopyname).remove_leading = (yyvsp[0].autopyname).remove_leading; break;
            }
        }
#line 5076 "sipgen\\parser.c"
    break;

  case 286: /* autopyname_arg: TK_REMOVELEADING '=' TK_STRING_VALUE  */
#line 2437 "sipgen\\metasrc\\parser.y"
                                                     {
            (yyval.autopyname).token = TK_REMOVELEADING;

            (yyval.autopyname).remove_leading = (yyvsp[0].text);
        }
#line 5086 "sipgen\\parser.c"
    break;

  case 287: /* docstring: TK_DOCSTRING docstring_args codeblock  */
#line 2444 "sipgen\\metasrc\\parser.y"
                                                  {
            (yyval.docstr) = sipMalloc(sizeof(docstringDef));

            (yyval.docstr)->signature = (yyvsp[-1].docstring).signature;
            (yyval.docstr)->text = (yyvsp[0].codeb)->frag;
            free((yyvsp[0].codeb));

            /* Format the docstring. */
            if ((yyvsp[-1].docstring).format == deindented)
            {
                const char *cp;
                char *dp;
                int min_indent, indent, skipping;

                /* Find the common indent. */
                min_indent = -1;
                indent = 0;
                skipping = FALSE;

                for (cp = (yyval.docstr)->text; *cp != '\0'; ++cp)
                {
                    if (skipping)
                    {
                        /*
                         * We have handled the indent and are just looking for
                         * the end of the line.
                         */
                        if (*cp == '\n')
                            skipping = FALSE;
                    }
                    else
                    {
                        if (*cp == ' ')
                        {
                            ++indent;
                        }
                        else if (*cp != '\n')
                        {
                            if (min_indent < 0 || min_indent > indent)
                                min_indent = indent;

                            /* Ignore the remaining characters of the line. */
                            skipping = TRUE;
                        }
                    }
                }

                /* In case the last line doesn't have a trailing newline. */
                if (min_indent < 0 || min_indent > indent)
                    min_indent = indent;

                /*
                 * Go through the text again removing the common indentation.
                 */
                cp = dp = (yyval.docstr)->text;

                while (*cp != '\0')
                {
                    const char *start = cp;
                    int non_blank = FALSE;

                    /* Find the end of the line. */
                    while (*cp != '\n' && *cp != '\0')
                        if (*cp++ != ' ')
                            non_blank = TRUE;

                    /* Find where we are copying from. */
                    if (non_blank)
                    {
                        start += min_indent;

                        while (*start != '\n' && *start != '\0')
                            *dp++ = *start++;
                    }

                    if (*cp == '\n')
                        *dp++ = *cp++;
                }

                *dp = '\0';
            }
        }
#line 5173 "sipgen\\parser.c"
    break;

  case 288: /* docstring_args: %empty  */
#line 2528 "sipgen\\metasrc\\parser.y"
                {
            (yyval.docstring).format = currentModule->defdocstringfmt;
            (yyval.docstring).signature = currentModule->defdocstringsig;
        }
#line 5182 "sipgen\\parser.c"
    break;

  case 289: /* docstring_args: TK_STRING_VALUE  */
#line 2532 "sipgen\\metasrc\\parser.y"
                        {
            resetLexerState();

            (yyval.docstring).format = convertFormat((yyvsp[0].text));
            (yyval.docstring).signature = currentModule->defdocstringsig;
        }
#line 5193 "sipgen\\parser.c"
    break;

  case 290: /* docstring_args: '(' docstring_arg_list ')'  */
#line 2538 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.docstring) = (yyvsp[-1].docstring);
        }
#line 5201 "sipgen\\parser.c"
    break;

  case 292: /* docstring_arg_list: docstring_arg_list ',' docstring_arg  */
#line 2544 "sipgen\\metasrc\\parser.y"
                                             {
            (yyval.docstring) = (yyvsp[-2].docstring);

            switch ((yyvsp[0].docstring).token)
            {
            case TK_FORMAT: (yyval.docstring).format = (yyvsp[0].docstring).format; break;
            case TK_SIGNATURE: (yyval.docstring).signature = (yyvsp[0].docstring).signature; break;
            }
        }
#line 5215 "sipgen\\parser.c"
    break;

  case 293: /* docstring_arg: TK_FORMAT '=' TK_STRING_VALUE  */
#line 2555 "sipgen\\metasrc\\parser.y"
                                              {
            (yyval.docstring).token = TK_FORMAT;

            (yyval.docstring).format = convertFormat((yyvsp[0].text));
            (yyval.docstring).signature = currentModule->defdocstringsig;
        }
#line 5226 "sipgen\\parser.c"
    break;

  case 294: /* docstring_arg: TK_SIGNATURE '=' TK_STRING_VALUE  */
#line 2561 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.docstring).token = TK_SIGNATURE;

            (yyval.docstring).format = currentModule->defdocstringfmt;
            (yyval.docstring).signature = convertSignature((yyvsp[0].text));
        }
#line 5237 "sipgen\\parser.c"
    break;

  case 295: /* optdocstring: %empty  */
#line 2569 "sipgen\\metasrc\\parser.y"
              {
            (yyval.docstr) = NULL;
        }
#line 5245 "sipgen\\parser.c"
    break;

  case 297: /* extract: TK_EXTRACT extract_args codeblock  */
#line 2575 "sipgen\\metasrc\\parser.y"
                                              {
            if ((yyvsp[-1].extract).id == NULL)
                yyerror("%Extract must have an 'id' argument");

            if (notSkipping())
                addExtractPart(currentSpec, (yyvsp[-1].extract).id, (yyvsp[-1].extract).order, (yyvsp[0].codeb));
        }
#line 5257 "sipgen\\parser.c"
    break;

  case 298: /* extract_args: TK_NAME_VALUE  */
#line 2584 "sipgen\\metasrc\\parser.y"
                              {
            resetLexerState();

            (yyval.extract).id = (yyvsp[0].text);
            (yyval.extract).order = -1;
        }
#line 5268 "sipgen\\parser.c"
    break;

  case 299: /* extract_args: '(' extract_arg_list ')'  */
#line 2590 "sipgen\\metasrc\\parser.y"
                                 {
            (yyval.extract) = (yyvsp[-1].extract);
        }
#line 5276 "sipgen\\parser.c"
    break;

  case 301: /* extract_arg_list: extract_arg_list ',' extract_arg  */
#line 2596 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.extract) = (yyvsp[-2].extract);

            switch ((yyvsp[0].extract).token)
            {
            case TK_ID: (yyval.extract).id = (yyvsp[0].extract).id; break;
            case TK_ORDER: (yyval.extract).order = (yyvsp[0].extract).order; break;
            }
        }
#line 5290 "sipgen\\parser.c"
    break;

  case 302: /* extract_arg: TK_ID '=' TK_NAME_VALUE  */
#line 2607 "sipgen\\metasrc\\parser.y"
                                        {
            (yyval.extract).token = TK_ID;

            (yyval.extract).id = (yyvsp[0].text);
            (yyval.extract).order = -1;
        }
#line 5301 "sipgen\\parser.c"
    break;

  case 303: /* extract_arg: TK_ORDER '=' TK_NUMBER_VALUE  */
#line 2613 "sipgen\\metasrc\\parser.y"
                                     {
            (yyval.extract).token = TK_ORDER;

            if ((yyvsp[0].number) < 0)
                yyerror("The 'order' of an %Extract directive must not be negative");

            (yyval.extract).id = NULL;
            (yyval.extract).order = (yyvsp[0].number);
        }
#line 5315 "sipgen\\parser.c"
    break;

  case 304: /* makefile: TK_MAKEFILE TK_PATH_VALUE optfilename codeblock  */
#line 2624 "sipgen\\metasrc\\parser.y"
                                                            {
            /* Deprecated. */
        }
#line 5323 "sipgen\\parser.c"
    break;

  case 307: /* codelines: codelines TK_CODELINE  */
#line 2633 "sipgen\\metasrc\\parser.y"
                              {
            (yyval.codeb) = (yyvsp[-1].codeb);

            append(&(yyval.codeb)->frag, (yyvsp[0].codeb)->frag);

            free((yyvsp[0].codeb)->frag);
            free((yyvsp[0].codeb));
        }
#line 5336 "sipgen\\parser.c"
    break;

  case 308: /* $@9: %empty  */
#line 2643 "sipgen\\metasrc\\parser.y"
                                                {
            if (notSkipping())
            {
                const char *annos[] = {
                    "NoScope",
                    "NoTypeHint",
                    "PyName",
                    NULL
                };

                checkAnnos(&(yyvsp[0].optflags), annos);

                if (sectionFlags != 0 && (sectionFlags & ~(SECT_IS_PUBLIC | SECT_IS_PROT)) != 0)
                    yyerror("Class enums must be in the public or protected sections");

                if (currentSpec->genc && (yyvsp[-2].boolean))
                    yyerror("Scoped enums not allowed in a C module");

                currentEnum = newEnum(currentSpec, currentModule,
                        currentMappedType, (yyvsp[-1].text), &(yyvsp[0].optflags), sectionFlags, (yyvsp[-2].boolean));
            }
        }
#line 5363 "sipgen\\parser.c"
    break;

  case 310: /* optenumkey: %empty  */
#line 2667 "sipgen\\metasrc\\parser.y"
            {
            (yyval.boolean) = FALSE;
        }
#line 5371 "sipgen\\parser.c"
    break;

  case 311: /* optenumkey: TK_CLASS  */
#line 2670 "sipgen\\metasrc\\parser.y"
                 {
            (yyval.boolean) = TRUE;
        }
#line 5379 "sipgen\\parser.c"
    break;

  case 312: /* optenumkey: TK_STRUCT  */
#line 2673 "sipgen\\metasrc\\parser.y"
                  {
            (yyval.boolean) = TRUE;
        }
#line 5387 "sipgen\\parser.c"
    break;

  case 313: /* optfilename: %empty  */
#line 2678 "sipgen\\metasrc\\parser.y"
                {
            (yyval.text) = NULL;
        }
#line 5395 "sipgen\\parser.c"
    break;

  case 314: /* optfilename: TK_PATH_VALUE  */
#line 2681 "sipgen\\metasrc\\parser.y"
                      {
            (yyval.text) = (yyvsp[0].text);
        }
#line 5403 "sipgen\\parser.c"
    break;

  case 315: /* optname: %empty  */
#line 2686 "sipgen\\metasrc\\parser.y"
            {
            (yyval.text) = NULL;
        }
#line 5411 "sipgen\\parser.c"
    break;

  case 316: /* optname: TK_NAME_VALUE  */
#line 2689 "sipgen\\metasrc\\parser.y"
                      {
            (yyval.text) = (yyvsp[0].text);
        }
#line 5419 "sipgen\\parser.c"
    break;

  case 323: /* enumline: TK_NAME_VALUE optenumassign optflags optcomma  */
#line 2704 "sipgen\\metasrc\\parser.y"
                                                      {
            if (notSkipping())
            {
                const char *annos[] = {
                    "NoTypeHint",
                    "PyName",
                    NULL
                };

                enumMemberDef *emd, **tail;

                checkAnnos(&(yyvsp[-1].optflags), annos);

                /* Note that we don't use the assigned value. */
                emd = sipMalloc(sizeof (enumMemberDef));

                emd->pyname = cacheName(currentSpec,
                        getPythonName(currentModule, &(yyvsp[-1].optflags), (yyvsp[-3].text)));
                emd->cname = (yyvsp[-3].text);
                emd->no_typehint = getNoTypeHint(&(yyvsp[-1].optflags));
                emd->ed = currentEnum;
                emd->platforms = currentPlatforms;
                emd->next = NULL;

                checkAttributes(currentSpec, currentModule, emd->ed->ecd,
                        emd->ed->emtd, emd->pyname->text, FALSE);

                /* Append to preserve the order. */
                for (tail = &currentEnum->members; *tail != NULL; tail = &(*tail)->next)
                    ;

                *tail = emd;

                if (inMainModule())
                    setIsUsedName(emd->pyname);
            }
        }
#line 5461 "sipgen\\parser.c"
    break;

  case 328: /* optassign: %empty  */
#line 2751 "sipgen\\metasrc\\parser.y"
            {
            (yyval.valp) = NULL;
        }
#line 5469 "sipgen\\parser.c"
    break;

  case 329: /* optassign: '=' expr  */
#line 2754 "sipgen\\metasrc\\parser.y"
                 {
            (yyval.valp) = (yyvsp[0].valp);
        }
#line 5477 "sipgen\\parser.c"
    break;

  case 331: /* expr: expr binop value  */
#line 2760 "sipgen\\metasrc\\parser.y"
                         {
            valueDef *vd;
 
            if ((yyvsp[-2].valp) -> vtype == string_value || (yyvsp[0].valp) -> vtype == string_value)
                yyerror("Invalid binary operator for string");
 
            /* Find the last value in the existing expression. */
 
            for (vd = (yyvsp[-2].valp); vd -> next != NULL; vd = vd -> next)
                ;
 
            vd -> vbinop = (yyvsp[-1].qchar);
            vd -> next = (yyvsp[0].valp);

            (yyval.valp) = (yyvsp[-2].valp);
        }
#line 5498 "sipgen\\parser.c"
    break;

  case 332: /* binop: '-'  */
#line 2778 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '-';
        }
#line 5506 "sipgen\\parser.c"
    break;

  case 333: /* binop: '+'  */
#line 2781 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '+';
        }
#line 5514 "sipgen\\parser.c"
    break;

  case 334: /* binop: '*'  */
#line 2784 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '*';
        }
#line 5522 "sipgen\\parser.c"
    break;

  case 335: /* binop: '/'  */
#line 2787 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '/';
        }
#line 5530 "sipgen\\parser.c"
    break;

  case 336: /* binop: '&'  */
#line 2790 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '&';
        }
#line 5538 "sipgen\\parser.c"
    break;

  case 337: /* binop: '|'  */
#line 2793 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '|';
        }
#line 5546 "sipgen\\parser.c"
    break;

  case 338: /* optunop: %empty  */
#line 2798 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '\0';
        }
#line 5554 "sipgen\\parser.c"
    break;

  case 339: /* optunop: '!'  */
#line 2801 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '!';
        }
#line 5562 "sipgen\\parser.c"
    break;

  case 340: /* optunop: '~'  */
#line 2804 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '~';
        }
#line 5570 "sipgen\\parser.c"
    break;

  case 341: /* optunop: '-'  */
#line 2807 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '-';
        }
#line 5578 "sipgen\\parser.c"
    break;

  case 342: /* optunop: '+'  */
#line 2810 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '+';
        }
#line 5586 "sipgen\\parser.c"
    break;

  case 343: /* optunop: '*'  */
#line 2813 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '*';
        }
#line 5594 "sipgen\\parser.c"
    break;

  case 344: /* optunop: '&'  */
#line 2816 "sipgen\\metasrc\\parser.y"
            {
            (yyval.qchar) = '&';
        }
#line 5602 "sipgen\\parser.c"
    break;

  case 345: /* value: optcast optunop simplevalue  */
#line 2821 "sipgen\\metasrc\\parser.y"
                                        {
            if ((yyvsp[-1].qchar) != '\0' && (yyvsp[0].value).vtype == string_value)
                yyerror("Invalid unary operator for string");
 
            /* Convert the value to a simple expression on the heap. */
            (yyval.valp) = sipMalloc(sizeof (valueDef));
 
            *(yyval.valp) = (yyvsp[0].value);
            (yyval.valp)->vunop = (yyvsp[-1].qchar);
            (yyval.valp)->vbinop = '\0';
            (yyval.valp)->cast = (yyvsp[-2].scpvalp);
            (yyval.valp)->next = NULL;
        }
#line 5620 "sipgen\\parser.c"
    break;

  case 346: /* optcast: %empty  */
#line 2836 "sipgen\\metasrc\\parser.y"
            {
            (yyval.scpvalp) = NULL;
        }
#line 5628 "sipgen\\parser.c"
    break;

  case 347: /* optcast: '(' scopedname ')'  */
#line 2839 "sipgen\\metasrc\\parser.y"
                               {
            (yyval.scpvalp) = (yyvsp[-1].scpvalp);
        }
#line 5636 "sipgen\\parser.c"
    break;

  case 348: /* scopedname: TK_SCOPE scopednamehead  */
#line 2844 "sipgen\\metasrc\\parser.y"
                                    {
            if (currentSpec->genc)
                yyerror("Scoped names are not allowed in a C module");

            (yyval.scpvalp) = scopeScopedName(NULL, (yyvsp[0].scpvalp));
        }
#line 5647 "sipgen\\parser.c"
    break;

  case 351: /* scopednamehead: scopednamehead TK_SCOPE scopepart  */
#line 2854 "sipgen\\metasrc\\parser.y"
                                          {
            if (currentSpec->genc)
                yyerror("Scoped names are not allowed in a C module");

            appendScopedName(&(yyvsp[-2].scpvalp), (yyvsp[0].scpvalp));
        }
#line 5658 "sipgen\\parser.c"
    break;

  case 352: /* scopepart: TK_NAME_VALUE  */
#line 2862 "sipgen\\metasrc\\parser.y"
                          {
            (yyval.scpvalp) = text2scopePart((yyvsp[0].text));
        }
#line 5666 "sipgen\\parser.c"
    break;

  case 353: /* bool_value: TK_TRUE_VALUE  */
#line 2867 "sipgen\\metasrc\\parser.y"
                          {
            (yyval.boolean) = TRUE;
        }
#line 5674 "sipgen\\parser.c"
    break;

  case 354: /* bool_value: TK_FALSE_VALUE  */
#line 2870 "sipgen\\metasrc\\parser.y"
                       {
            (yyval.boolean) = FALSE;
        }
#line 5682 "sipgen\\parser.c"
    break;

  case 355: /* simplevalue: scopedname  */
#line 2875 "sipgen\\metasrc\\parser.y"
                           {
            /*
             * We let the C++ compiler decide if the value is a valid one - no
             * point in building a full C++ parser here.
             */

            (yyval.value).vtype = scoped_value;
            (yyval.value).u.vscp = (yyvsp[0].scpvalp);
        }
#line 5696 "sipgen\\parser.c"
    break;

  case 356: /* simplevalue: basetype '(' exprlist ')'  */
#line 2884 "sipgen\\metasrc\\parser.y"
                                  {
            fcallDef *fcd;

            fcd = sipMalloc(sizeof (fcallDef));
            *fcd = (yyvsp[-1].fcall);
            fcd -> type = (yyvsp[-3].memArg);

            (yyval.value).vtype = fcall_value;
            (yyval.value).u.fcd = fcd;
        }
#line 5711 "sipgen\\parser.c"
    break;

  case 357: /* simplevalue: TK_REAL_VALUE  */
#line 2894 "sipgen\\metasrc\\parser.y"
                      {
            (yyval.value).vtype = real_value;
            (yyval.value).u.vreal = (yyvsp[0].real);
        }
#line 5720 "sipgen\\parser.c"
    break;

  case 358: /* simplevalue: TK_NUMBER_VALUE  */
#line 2898 "sipgen\\metasrc\\parser.y"
                        {
            (yyval.value).vtype = numeric_value;
            (yyval.value).u.vnum = (yyvsp[0].number);
        }
#line 5729 "sipgen\\parser.c"
    break;

  case 359: /* simplevalue: bool_value  */
#line 2902 "sipgen\\metasrc\\parser.y"
                   {
            (yyval.value).vtype = numeric_value;
            (yyval.value).u.vnum = (yyvsp[0].boolean);
        }
#line 5738 "sipgen\\parser.c"
    break;

  case 360: /* simplevalue: TK_NULL_VALUE  */
#line 2906 "sipgen\\metasrc\\parser.y"
                      {
            (yyval.value).vtype = numeric_value;
            (yyval.value).u.vnum = 0;
        }
#line 5747 "sipgen\\parser.c"
    break;

  case 361: /* simplevalue: TK_STRING_VALUE  */
#line 2910 "sipgen\\metasrc\\parser.y"
                        {
            (yyval.value).vtype = string_value;
            (yyval.value).u.vstr = (yyvsp[0].text);
        }
#line 5756 "sipgen\\parser.c"
    break;

  case 362: /* simplevalue: TK_QCHAR_VALUE  */
#line 2914 "sipgen\\metasrc\\parser.y"
                       {
            (yyval.value).vtype = qchar_value;
            (yyval.value).u.vqchar = (yyvsp[0].qchar);
        }
#line 5765 "sipgen\\parser.c"
    break;

  case 363: /* exprlist: %empty  */
#line 2920 "sipgen\\metasrc\\parser.y"
            {
            /* No values. */

            (yyval.fcall).nrArgs = 0;
        }
#line 5775 "sipgen\\parser.c"
    break;

  case 364: /* exprlist: expr  */
#line 2925 "sipgen\\metasrc\\parser.y"
             {
            /* The single or first expression. */

            (yyval.fcall).args[0] = (yyvsp[0].valp);
            (yyval.fcall).nrArgs = 1;
        }
#line 5786 "sipgen\\parser.c"
    break;

  case 365: /* exprlist: exprlist ',' expr  */
#line 2931 "sipgen\\metasrc\\parser.y"
                          {
            /* Check that it wasn't ...(,expression...). */

            if ((yyval.fcall).nrArgs == 0)
                yyerror("First argument to function call is missing");

            /* Check there is room. */

            if ((yyvsp[-2].fcall).nrArgs == MAX_NR_ARGS)
                yyerror("Internal error - increase the value of MAX_NR_ARGS");

            (yyval.fcall) = (yyvsp[-2].fcall);

            (yyval.fcall).args[(yyval.fcall).nrArgs] = (yyvsp[0].valp);
            (yyval.fcall).nrArgs++;
        }
#line 5807 "sipgen\\parser.c"
    break;

  case 366: /* typedef: TK_TYPEDEF cpptype TK_NAME_VALUE optflags ';' optdocstring  */
#line 2949 "sipgen\\metasrc\\parser.y"
                                                                       {
            if (notSkipping())
            {
                const char *annos[] = {
                    "Capsule",
                    "DocType",
                    "Encoding",
                    "NoTypeName",
                    "PyInt",
                    "PyName",
                    "TypeHint",
                    "TypeHintIn",
                    "TypeHintOut",
                    NULL
                };

                checkAnnos(&(yyvsp[-2].optflags), annos);

                applyTypeFlags(currentModule, &(yyvsp[-4].memArg), &(yyvsp[-2].optflags));
                newTypedef(currentSpec, currentModule, (yyvsp[-3].text), &(yyvsp[-4].memArg), &(yyvsp[-2].optflags), (yyvsp[0].docstr));
            }
        }
#line 5834 "sipgen\\parser.c"
    break;

  case 367: /* typedef: TK_TYPEDEF cpptype '(' '*' TK_NAME_VALUE ')' '(' cpptypelist ')' optflags ';' optdocstring  */
#line 2971 "sipgen\\metasrc\\parser.y"
                                                                                                   {
            if (notSkipping())
            {
                const char *annos[] = {
                    "DocType",
                    "Encoding",
                    "NoTypeName",
                    "PyInt",
                    "PyName",
                    "TypeHint",
                    "TypeHintIn",
                    "TypeHintOut",
                    NULL
                };

                signatureDef *sig;
                argDef ftype;

                checkAnnos(&(yyvsp[-2].optflags), annos);

                applyTypeFlags(currentModule, &(yyvsp[-10].memArg), &(yyvsp[-2].optflags));

                memset(&ftype, 0, sizeof (argDef));

                /* Create the full signature on the heap. */
                sig = sipMalloc(sizeof (signatureDef));
                *sig = (yyvsp[-4].signature);
                sig->result = (yyvsp[-10].memArg);

                /* Create the full type. */
                ftype.atype = function_type;
                ftype.nrderefs = 1;
                ftype.u.sa = sig;

                newTypedef(currentSpec, currentModule, (yyvsp[-7].text), &ftype, &(yyvsp[-2].optflags), (yyvsp[0].docstr));
            }
        }
#line 5876 "sipgen\\parser.c"
    break;

  case 368: /* $@10: %empty  */
#line 3010 "sipgen\\metasrc\\parser.y"
                                 {
            if (currentSpec -> genc && (yyvsp[0].scpvalp)->next != NULL)
                yyerror("Namespaces not allowed in a C module");

            if (notSkipping())
                currentSupers = NULL;
        }
#line 5888 "sipgen\\parser.c"
    break;

  case 369: /* $@11: %empty  */
#line 3016 "sipgen\\metasrc\\parser.y"
                                {
            if (notSkipping())
            {
                const char *annos[] = {
                    "Abstract",
                    "AllowNone",
                    "API",
                    "DelayDtor",
                    "Deprecated",
                    "ExportDerived",
                    "External",
                    "FileExtension",
                    "Metatype",
                    "Mixin",
                    "NoDefaultCtors",
                    "NoTypeHint",
                    "PyName",
                    "PyQtFlags",
                    "PyQtInterface",
                    "PyQtNoQMetaObject",
                    "Supertype",
                    "TypeHint",
                    "TypeHintIn",
                    "TypeHintOut",
                    "TypeHintValue",
                    "VirtualErrorHandler",
                    NULL
                };

                checkAnnos(&(yyvsp[0].optflags), annos);

                if (currentSpec->genc && currentSupers != NULL)
                    yyerror("Super-classes not allowed in a C module struct");

                defineClass((yyvsp[-3].scpvalp), currentSupers, &(yyvsp[0].optflags));
                sectionFlags = SECT_IS_PUBLIC;
            }
        }
#line 5931 "sipgen\\parser.c"
    break;

  case 370: /* struct: TK_STRUCT scopedname $@10 superclasses optflags $@11 optclassbody ';'  */
#line 3053 "sipgen\\metasrc\\parser.y"
                           {
            if (notSkipping())
                completeClass((yyvsp[-6].scpvalp), &(yyvsp[-3].optflags), (yyvsp[-1].boolean));
        }
#line 5940 "sipgen\\parser.c"
    break;

  case 371: /* $@12: %empty  */
#line 3059 "sipgen\\metasrc\\parser.y"
                     {currentIsTemplate = TRUE;}
#line 5946 "sipgen\\parser.c"
    break;

  case 372: /* classtmpl: template $@12 class  */
#line 3059 "sipgen\\metasrc\\parser.y"
                                                       {
            if (currentSpec->genc)
                yyerror("Class templates not allowed in a C module");

            if (notSkipping())
            {
                classTmplDef *tcd;

                /*
                 * Make sure there is room for the extra class name argument.
                 */
                if ((yyvsp[-2].signature).nrArgs == MAX_NR_ARGS)
                    yyerror("Internal error - increase the value of MAX_NR_ARGS");

                tcd = sipMalloc(sizeof (classTmplDef));
                tcd->sig = (yyvsp[-2].signature);
                tcd->cd = (yyvsp[0].klass);
                tcd->next = currentSpec->classtemplates;

                currentSpec->classtemplates = tcd;
            }

            currentIsTemplate = FALSE;
        }
#line 5975 "sipgen\\parser.c"
    break;

  case 373: /* template: TK_TEMPLATE '<' cpptypelist '>'  */
#line 3085 "sipgen\\metasrc\\parser.y"
                                            {
            (yyval.signature) = (yyvsp[-1].signature);
        }
#line 5983 "sipgen\\parser.c"
    break;

  case 374: /* $@13: %empty  */
#line 3090 "sipgen\\metasrc\\parser.y"
                            {
            if (currentSpec->genc)
                yyerror("Class definition not allowed in a C module");

            if (notSkipping())
                currentSupers = NULL;
        }
#line 5995 "sipgen\\parser.c"
    break;

  case 375: /* $@14: %empty  */
#line 3096 "sipgen\\metasrc\\parser.y"
                                {
            if (notSkipping())
            {
                const char *annos[] = {
                    "Abstract",
                    "AllowNone",
                    "API",
                    "DelayDtor",
                    "Deprecated",
                    "ExportDerived",
                    "External",
                    "FileExtension",
                    "Metatype",
                    "Mixin",
                    "NoDefaultCtors",
                    "PyName",
                    "PyQtFlags",
                    "PyQtInterface",
                    "PyQtNoQMetaObject",
                    "Supertype",
                    "TypeHint",
                    "TypeHintIn",
                    "TypeHintOut",
                    "TypeHintValue",
                    "VirtualErrorHandler",
                    NULL
                };

                checkAnnos(&(yyvsp[0].optflags), annos);

                defineClass((yyvsp[-3].scpvalp), currentSupers, &(yyvsp[0].optflags));
                sectionFlags = SECT_IS_PRIVATE;
            }
        }
#line 6034 "sipgen\\parser.c"
    break;

  case 376: /* class: TK_CLASS scopedname $@13 superclasses optflags $@14 optclassbody ';'  */
#line 3129 "sipgen\\metasrc\\parser.y"
                           {
            if (notSkipping())
                (yyval.klass) = completeClass((yyvsp[-6].scpvalp), &(yyvsp[-3].optflags), (yyvsp[-1].boolean));
        }
#line 6043 "sipgen\\parser.c"
    break;

  case 381: /* superclass: class_access scopedname  */
#line 3143 "sipgen\\metasrc\\parser.y"
                                    {
            if (notSkipping() && (yyvsp[-1].token) == TK_PUBLIC)
            {
                argDef ad;
                classDef *super;
                scopedNameDef *snd = (yyvsp[0].scpvalp);

                /*
                 * This is a hack to allow typedef'ed classes to be used before
                 * we have resolved the typedef definitions.  Unlike elsewhere,
                 * we require that the typedef is defined before being used.
                 */
                for (;;)
                {
                    ad.atype = no_type;
                    ad.argflags = 0;
                    ad.nrderefs = 0;
                    ad.original_type = NULL;

                    searchTypedefs(currentSpec, snd, &ad);

                    if (ad.atype != defined_type)
                        break;

                    if (ad.nrderefs != 0 || isConstArg(&ad) || isReference(&ad))
                        break;

                    snd = ad.u.snd;
                }

                if (ad.atype != no_type)
                    yyerror("Super-class list contains an invalid type");

                /*
                 * This is a bug because we should look in the local scope
                 * rather than assume it is in the global scope.
                 */
                if (snd->name[0] != '\0')
                    snd = scopeScopedName(NULL, snd);

                /*
                 * Note that passing NULL as the API is a bug.  Instead we
                 * should pass the API of the sub-class being defined,
                 * otherwise we cannot create sub-classes of versioned classes.
                 */
                super = findClass(currentSpec, class_iface, NULL, snd,
                        currentIsTemplate);
                appendToClassList(&currentSupers, super);
            }
        }
#line 6098 "sipgen\\parser.c"
    break;

  case 382: /* class_access: %empty  */
#line 3195 "sipgen\\metasrc\\parser.y"
                {
        (yyval.token) = TK_PUBLIC;
        }
#line 6106 "sipgen\\parser.c"
    break;

  case 383: /* class_access: TK_PUBLIC  */
#line 3198 "sipgen\\metasrc\\parser.y"
                  {
        (yyval.token) = TK_PUBLIC;
        }
#line 6114 "sipgen\\parser.c"
    break;

  case 384: /* class_access: TK_PROTECTED  */
#line 3201 "sipgen\\metasrc\\parser.y"
                     {
        (yyval.token) = TK_PROTECTED;
        }
#line 6122 "sipgen\\parser.c"
    break;

  case 385: /* class_access: TK_PRIVATE  */
#line 3204 "sipgen\\metasrc\\parser.y"
                   {
        (yyval.token) = TK_PRIVATE;
        }
#line 6130 "sipgen\\parser.c"
    break;

  case 386: /* optclassbody: %empty  */
#line 3209 "sipgen\\metasrc\\parser.y"
                {
            (yyval.boolean) = FALSE;
        }
#line 6138 "sipgen\\parser.c"
    break;

  case 387: /* optclassbody: '{' classbody '}'  */
#line 3212 "sipgen\\metasrc\\parser.y"
                          {
            (yyval.boolean) = TRUE;
        }
#line 6146 "sipgen\\parser.c"
    break;

  case 401: /* classline: docstring  */
#line 3232 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->docstring != NULL)
                    yyerror("%Docstring already given for class");

                scope->docstring = (yyvsp[0].docstr);
            }
        }
#line 6162 "sipgen\\parser.c"
    break;

  case 402: /* classline: typecode  */
#line 3243 "sipgen\\metasrc\\parser.y"
                 {
            if (notSkipping())
                appendCodeBlock(&currentScope()->cppcode, (yyvsp[0].codeb));
        }
#line 6171 "sipgen\\parser.c"
    break;

  case 403: /* classline: typehdrcode  */
#line 3247 "sipgen\\metasrc\\parser.y"
                    {
            if (notSkipping())
                appendCodeBlock(&currentScope()->iff->hdrcode, (yyvsp[0].codeb));
        }
#line 6180 "sipgen\\parser.c"
    break;

  case 404: /* classline: travcode  */
#line 3251 "sipgen\\metasrc\\parser.y"
                 {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->travcode != NULL)
                    yyerror("%GCTraverseCode already given for class");

                appendCodeBlock(&scope->travcode, (yyvsp[0].codeb));
            }
        }
#line 6196 "sipgen\\parser.c"
    break;

  case 405: /* classline: clearcode  */
#line 3262 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->clearcode != NULL)
                    yyerror("%GCClearCode already given for class");

                appendCodeBlock(&scope->clearcode, (yyvsp[0].codeb));
            }
        }
#line 6212 "sipgen\\parser.c"
    break;

  case 406: /* classline: getbufcode  */
#line 3273 "sipgen\\metasrc\\parser.y"
                   {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->getbufcode != NULL)
                    yyerror("%BIGetBufferCode already given for class");

                appendCodeBlock(&scope->getbufcode, (yyvsp[0].codeb));
            }
        }
#line 6228 "sipgen\\parser.c"
    break;

  case 407: /* classline: releasebufcode  */
#line 3284 "sipgen\\metasrc\\parser.y"
                       {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->releasebufcode != NULL)
                    yyerror("%BIReleaseBufferCode already given for class");

                appendCodeBlock(&scope->releasebufcode, (yyvsp[0].codeb));
            }
        }
#line 6244 "sipgen\\parser.c"
    break;

  case 408: /* classline: readbufcode  */
#line 3295 "sipgen\\metasrc\\parser.y"
                    {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->readbufcode != NULL)
                    yyerror("%BIGetReadBufferCode already given for class");

                appendCodeBlock(&scope->readbufcode, (yyvsp[0].codeb));
            }
        }
#line 6260 "sipgen\\parser.c"
    break;

  case 409: /* classline: writebufcode  */
#line 3306 "sipgen\\metasrc\\parser.y"
                     {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->writebufcode != NULL)
                    yyerror("%BIGetWriteBufferCode already given for class");

                appendCodeBlock(&scope->writebufcode, (yyvsp[0].codeb));
            }
        }
#line 6276 "sipgen\\parser.c"
    break;

  case 410: /* classline: segcountcode  */
#line 3317 "sipgen\\metasrc\\parser.y"
                     {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->segcountcode != NULL)
                    yyerror("%BIGetSegCountCode already given for class");

                appendCodeBlock(&scope->segcountcode, (yyvsp[0].codeb));
            }
        }
#line 6292 "sipgen\\parser.c"
    break;

  case 411: /* classline: charbufcode  */
#line 3328 "sipgen\\metasrc\\parser.y"
                    {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->charbufcode != NULL)
                    yyerror("%BIGetCharBufferCode already given for class");

                appendCodeBlock(&scope->charbufcode, (yyvsp[0].codeb));
            }
        }
#line 6308 "sipgen\\parser.c"
    break;

  case 412: /* classline: instancecode  */
#line 3339 "sipgen\\metasrc\\parser.y"
                     {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->instancecode != NULL)
                    yyerror("%InstanceCode already given for class");

                appendCodeBlock(&scope->instancecode, (yyvsp[0].codeb));
            }
        }
#line 6324 "sipgen\\parser.c"
    break;

  case 413: /* classline: picklecode  */
#line 3350 "sipgen\\metasrc\\parser.y"
                   {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->picklecode != NULL)
                    yyerror("%PickleCode already given for class");

                appendCodeBlock(&scope->picklecode, (yyvsp[0].codeb));
            }
        }
#line 6340 "sipgen\\parser.c"
    break;

  case 414: /* classline: finalcode  */
#line 3361 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->finalcode != NULL)
                    yyerror("%FinalisationCode already given for class");

                appendCodeBlock(&scope->finalcode, (yyvsp[0].codeb));
            }
        }
#line 6356 "sipgen\\parser.c"
    break;

  case 415: /* classline: classtypehintcode  */
#line 3372 "sipgen\\metasrc\\parser.y"
                          {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->typehintcode != NULL)
                    yyerror("%TypeHintCode already given for class");

                appendCodeBlock(&scope->typehintcode, (yyvsp[0].codeb));
            }
        }
#line 6372 "sipgen\\parser.c"
    break;

  case 419: /* classline: TK_TOSUBCLASS codeblock  */
#line 3386 "sipgen\\metasrc\\parser.y"
                                {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->convtosubcode != NULL)
                    yyerror("Class has more than one %ConvertToSubClassCode directive");

                appendCodeBlock(&scope->convtosubcode, (yyvsp[0].codeb));
            }
        }
#line 6388 "sipgen\\parser.c"
    break;

  case 420: /* classline: TK_TOTYPE codeblock  */
#line 3397 "sipgen\\metasrc\\parser.y"
                            {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->convtocode != NULL)
                    yyerror("Class has more than one %ConvertToTypeCode directive");

                appendCodeBlock(&scope->convtocode, (yyvsp[0].codeb));
            }
        }
#line 6404 "sipgen\\parser.c"
    break;

  case 421: /* classline: TK_FROMTYPE codeblock  */
#line 3408 "sipgen\\metasrc\\parser.y"
                              {
            if (notSkipping())
            {
                classDef *scope = currentScope();

                if (scope->convfromcode != NULL)
                    yyerror("Class has more than one %ConvertFromTypeCode directive");

                appendCodeBlock(&scope->convfromcode, (yyvsp[0].codeb));
            }
        }
#line 6420 "sipgen\\parser.c"
    break;

  case 422: /* classline: TK_PUBLIC optslot ':'  */
#line 3419 "sipgen\\metasrc\\parser.y"
                              {
            if (currentSpec -> genc)
                yyerror("public section not allowed in a C module");

            if (notSkipping())
                sectionFlags = SECT_IS_PUBLIC | (yyvsp[-1].number);
        }
#line 6432 "sipgen\\parser.c"
    break;

  case 423: /* classline: TK_PROTECTED optslot ':'  */
#line 3426 "sipgen\\metasrc\\parser.y"
                                 {
            if (currentSpec -> genc)
                yyerror("protected section not allowed in a C module");

            if (notSkipping())
                sectionFlags = SECT_IS_PROT | (yyvsp[-1].number);
        }
#line 6444 "sipgen\\parser.c"
    break;

  case 424: /* classline: TK_PRIVATE optslot ':'  */
#line 3433 "sipgen\\metasrc\\parser.y"
                               {
            if (currentSpec -> genc)
                yyerror("private section not allowed in a C module");

            if (notSkipping())
                sectionFlags = SECT_IS_PRIVATE | (yyvsp[-1].number);
        }
#line 6456 "sipgen\\parser.c"
    break;

  case 425: /* classline: TK_SIGNALS ':'  */
#line 3440 "sipgen\\metasrc\\parser.y"
                       {
            if (currentSpec -> genc)
                yyerror("signals section not allowed in a C module");

            if (notSkipping())
                sectionFlags = SECT_IS_SIGNAL;
        }
#line 6468 "sipgen\\parser.c"
    break;

  case 426: /* property: TK_PROPERTY property_args property_body  */
#line 3449 "sipgen\\metasrc\\parser.y"
                                                    {
            if ((yyvsp[-1].property).name == NULL)
                yyerror("A %Property directive must have a 'name' argument");

            if ((yyvsp[-1].property).get == NULL)
                yyerror("A %Property directive must have a 'get' argument");

            if (notSkipping())
                addProperty(currentSpec, currentModule, currentScope(),
                        (yyvsp[-1].property).name, (yyvsp[-1].property).get, (yyvsp[-1].property).set, (yyvsp[0].property).docstring);
        }
#line 6484 "sipgen\\parser.c"
    break;

  case 427: /* property_args: '(' property_arg_list ')'  */
#line 3462 "sipgen\\metasrc\\parser.y"
                                          {
            (yyval.property) = (yyvsp[-1].property);
        }
#line 6492 "sipgen\\parser.c"
    break;

  case 429: /* property_arg_list: property_arg_list ',' property_arg  */
#line 3468 "sipgen\\metasrc\\parser.y"
                                           {
            (yyval.property) = (yyvsp[-2].property);

            switch ((yyvsp[0].property).token)
            {
            case TK_GET: (yyval.property).get = (yyvsp[0].property).get; break;
            case TK_NAME: (yyval.property).name = (yyvsp[0].property).name; break;
            case TK_SET: (yyval.property).set = (yyvsp[0].property).set; break;
            }
        }
#line 6507 "sipgen\\parser.c"
    break;

  case 430: /* property_arg: TK_GET '=' TK_NAME_VALUE  */
#line 3480 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.property).token = TK_GET;

            (yyval.property).get = (yyvsp[0].text);
            (yyval.property).name = NULL;
            (yyval.property).set = NULL;
        }
#line 6519 "sipgen\\parser.c"
    break;

  case 431: /* property_arg: TK_NAME '=' name_or_string  */
#line 3487 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.property).token = TK_NAME;

            (yyval.property).get = NULL;
            (yyval.property).name = (yyvsp[0].text);
            (yyval.property).set = NULL;
        }
#line 6531 "sipgen\\parser.c"
    break;

  case 432: /* property_arg: TK_SET '=' TK_NAME_VALUE  */
#line 3494 "sipgen\\metasrc\\parser.y"
                                 {
            (yyval.property).token = TK_SET;

            (yyval.property).get = NULL;
            (yyval.property).name = NULL;
            (yyval.property).set = (yyvsp[0].text);
        }
#line 6543 "sipgen\\parser.c"
    break;

  case 433: /* property_body: %empty  */
#line 3503 "sipgen\\metasrc\\parser.y"
                {
            (yyval.property).token = 0;
            (yyval.property).docstring = NULL;
        }
#line 6552 "sipgen\\parser.c"
    break;

  case 434: /* property_body: '{' property_body_directives '}' ';'  */
#line 3507 "sipgen\\metasrc\\parser.y"
                                             {
            (yyval.property) = (yyvsp[-2].property);
        }
#line 6560 "sipgen\\parser.c"
    break;

  case 436: /* property_body_directives: property_body_directives property_body_directive  */
#line 3513 "sipgen\\metasrc\\parser.y"
                                                         {
            (yyval.property) = (yyvsp[-1].property);

            switch ((yyvsp[0].property).token)
            {
            case TK_DOCSTRING: (yyval.property).docstring = (yyvsp[0].property).docstring; break;
            }
        }
#line 6573 "sipgen\\parser.c"
    break;

  case 437: /* property_body_directive: ifstart  */
#line 3523 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.property).token = TK_IF;
        }
#line 6581 "sipgen\\parser.c"
    break;

  case 438: /* property_body_directive: ifend  */
#line 3526 "sipgen\\metasrc\\parser.y"
              {
            (yyval.property).token = TK_END;
        }
#line 6589 "sipgen\\parser.c"
    break;

  case 439: /* property_body_directive: docstring  */
#line 3529 "sipgen\\metasrc\\parser.y"
                  {
            if (notSkipping())
            {
                (yyval.property).token = TK_DOCSTRING;
                (yyval.property).docstring = (yyvsp[0].docstr);
            }
            else
            {
                (yyval.property).token = 0;
                (yyval.property).docstring = NULL;
            }
        }
#line 6606 "sipgen\\parser.c"
    break;

  case 442: /* optslot: %empty  */
#line 3547 "sipgen\\metasrc\\parser.y"
            {
            (yyval.number) = 0;
        }
#line 6614 "sipgen\\parser.c"
    break;

  case 443: /* optslot: TK_SLOTS  */
#line 3550 "sipgen\\metasrc\\parser.y"
                 {
            (yyval.number) = SECT_IS_SLOT;
        }
#line 6622 "sipgen\\parser.c"
    break;

  case 444: /* dtor: optvirtual '~' TK_NAME_VALUE '(' ')' optexceptions optabstract optflags ';' premethodcode methodcode virtualcatchercode  */
#line 3555 "sipgen\\metasrc\\parser.y"
                                                                                                                                    {
            /* Note that we allow non-virtual dtors in C modules. */

            if (notSkipping())
            {
                const char *annos[] = {
                    "HoldGIL",
                    "ReleaseGIL",
                    NULL
                };

                classDef *cd = currentScope();

                checkAnnos(&(yyvsp[-4].optflags), annos);

                if (strcmp(classBaseName(cd),(yyvsp[-9].text)) != 0)
                    yyerror("Destructor doesn't have the same name as its class");

                if (isDtor(cd))
                    yyerror("Destructor has already been defined");

                if (currentSpec -> genc && (yyvsp[-2].codeb) == NULL)
                    yyerror("Destructor in C modules must include %MethodCode");


                appendCodeBlock(&cd->dealloccode, (yyvsp[-2].codeb)); /* premethodcode */
                appendCodeBlock(&cd->dealloccode, (yyvsp[-1].codeb)); /* methodcode */
                appendCodeBlock(&cd->dtorcode, (yyvsp[0].codeb));
                cd -> dtorexceptions = (yyvsp[-6].throwlist);

                /*
                 * Note that we don't apply the protected/public hack to dtors
                 * as it (I think) may change the behaviour of the wrapped API.
                 */
                cd->classflags |= sectionFlags;

                if ((yyvsp[-5].number))
                {
                    if (!(yyvsp[-11].number))
                        yyerror("Abstract destructor must be virtual");

                    setIsAbstractClass(cd);
                }

                /*
                 * The class has a shadow if we have a virtual dtor or some
                 * dtor code.
                 */
                if ((yyvsp[-11].number) || (yyvsp[-1].codeb) != NULL)
                {
                    if (currentSpec -> genc)
                        yyerror("Virtual destructor or %VirtualCatcherCode not allowed in a C module");

                    setNeedsShadow(cd);
                }

                if (getReleaseGIL(&(yyvsp[-4].optflags)))
                    setIsReleaseGILDtor(cd);
                else if (getHoldGIL(&(yyvsp[-4].optflags)))
                    setIsHoldGILDtor(cd);
            }
        }
#line 6689 "sipgen\\parser.c"
    break;

  case 445: /* $@15: %empty  */
#line 3619 "sipgen\\metasrc\\parser.y"
                        {currentCtorIsExplicit = TRUE;}
#line 6695 "sipgen\\parser.c"
    break;

  case 448: /* simplector: TK_NAME_VALUE '(' arglist ')' optexceptions optflags optctorsig ';' optdocstring premethodcode methodcode  */
#line 3623 "sipgen\\metasrc\\parser.y"
                                                                                                                      {
            /* Note that we allow ctors in C modules. */

            if (notSkipping())
            {
                const char *annos[] = {
                    "API",
                    "Default",
                    "Deprecated",
                    "HoldGIL",
                    "KeywordArgs",
                    "NoDerived",
                    "NoRaisesPyException",
                    "NoTypeHint",
                    "PostHook",
                    "PreHook",
                    "RaisesPyException",
                    "ReleaseGIL",
                    "Transfer",
                    NULL
                };

                checkAnnos(&(yyvsp[-5].optflags), annos);

                if (currentSpec -> genc)
                {
                    if ((yyvsp[-1].codeb) == NULL && (yyvsp[-8].signature).nrArgs != 0)
                        yyerror("Constructors with arguments in C modules must include %MethodCode");

                    if (currentCtorIsExplicit)
                        yyerror("Explicit constructors not allowed in a C module");
                }

                if ((sectionFlags & (SECT_IS_PUBLIC | SECT_IS_PROT | SECT_IS_PRIVATE)) == 0)
                    yyerror("Constructor must be in the public, private or protected sections");

                newCtor(currentModule, (yyvsp[-10].text), sectionFlags, &(yyvsp[-8].signature), &(yyvsp[-5].optflags), (yyvsp[0].codeb), (yyvsp[-6].throwlist), (yyvsp[-4].optsignature),
                        currentCtorIsExplicit, (yyvsp[-2].docstr), (yyvsp[-1].codeb));
            }

            free((yyvsp[-10].text));

            currentCtorIsExplicit = FALSE;
        }
#line 6744 "sipgen\\parser.c"
    break;

  case 449: /* optctorsig: %empty  */
#line 3669 "sipgen\\metasrc\\parser.y"
            {
            (yyval.optsignature) = NULL;
        }
#line 6752 "sipgen\\parser.c"
    break;

  case 450: /* $@16: %empty  */
#line 3672 "sipgen\\metasrc\\parser.y"
            {
            parsingCSignature = TRUE;
        }
#line 6760 "sipgen\\parser.c"
    break;

  case 451: /* optctorsig: '[' $@16 '(' arglist ')' ']'  */
#line 3674 "sipgen\\metasrc\\parser.y"
                              {
            (yyval.optsignature) = sipMalloc(sizeof (signatureDef));

            *(yyval.optsignature) = (yyvsp[-2].signature);

            parsingCSignature = FALSE;
        }
#line 6772 "sipgen\\parser.c"
    break;

  case 452: /* optsig: %empty  */
#line 3683 "sipgen\\metasrc\\parser.y"
        {
            (yyval.optsignature) = NULL;
        }
#line 6780 "sipgen\\parser.c"
    break;

  case 453: /* $@17: %empty  */
#line 3686 "sipgen\\metasrc\\parser.y"
            {
            parsingCSignature = TRUE;
        }
#line 6788 "sipgen\\parser.c"
    break;

  case 454: /* optsig: '[' $@17 cpptype '(' arglist ')' ']'  */
#line 3688 "sipgen\\metasrc\\parser.y"
                                      {
            (yyval.optsignature) = sipMalloc(sizeof (signatureDef));

            *(yyval.optsignature) = (yyvsp[-2].signature);
            (yyval.optsignature)->result = (yyvsp[-4].memArg);

            parsingCSignature = FALSE;
        }
#line 6801 "sipgen\\parser.c"
    break;

  case 455: /* optvirtual: %empty  */
#line 3698 "sipgen\\metasrc\\parser.y"
            {
            (yyval.number) = FALSE;
        }
#line 6809 "sipgen\\parser.c"
    break;

  case 456: /* optvirtual: TK_VIRTUAL  */
#line 3701 "sipgen\\metasrc\\parser.y"
                   {
            (yyval.number) = TRUE;
        }
#line 6817 "sipgen\\parser.c"
    break;

  case 457: /* function: cpptype TK_NAME_VALUE '(' arglist ')' optconst optfinal optexceptions optabstract optflags optsig ';' optdocstring premethodcode methodcode virtualcatchercode virtualcallcode  */
#line 3706 "sipgen\\metasrc\\parser.y"
                                                                                                                                                                                           {
            if (notSkipping())
            {
                applyTypeFlags(currentModule, &(yyvsp[-16].memArg), &(yyvsp[-7].optflags));

                (yyvsp[-13].signature).result = (yyvsp[-16].memArg);

                newFunction(currentSpec, currentModule, currentScope(), NULL,
                        NULL, sectionFlags, currentIsStatic, currentIsSignal,
                        currentIsSlot, currentOverIsVirt, (yyvsp[-15].text), &(yyvsp[-13].signature), (yyvsp[-11].number), (yyvsp[-8].number),
                        &(yyvsp[-7].optflags), (yyvsp[-2].codeb), (yyvsp[-1].codeb), (yyvsp[0].codeb), (yyvsp[-9].throwlist), (yyvsp[-6].optsignature), (yyvsp[-4].docstr), (yyvsp[-10].number), (yyvsp[-3].codeb));
            }

            currentIsStatic = FALSE;
            currentIsSignal = FALSE;
            currentIsSlot = FALSE;
            currentOverIsVirt = FALSE;
        }
#line 6840 "sipgen\\parser.c"
    break;

  case 458: /* function: cpptype TK_OPERATOR '=' '(' cpptype ')' ';'  */
#line 3724 "sipgen\\metasrc\\parser.y"
                                                    {
            /*
             * It looks like an assignment operator (though we don't bother to
             * check the types) so make sure it is private.
             */
            if (notSkipping())
            {
                classDef *cd = currentScope();

                if (cd == NULL || !(sectionFlags & SECT_IS_PRIVATE))
                    yyerror("Assignment operators may only be defined as private");

                setCannotAssign(cd);
            }

            currentIsStatic = FALSE;
            currentIsSignal = FALSE;
            currentIsSlot = FALSE;
            currentOverIsVirt = FALSE;
        }
#line 6865 "sipgen\\parser.c"
    break;

  case 459: /* function: cpptype TK_OPERATOR operatorname '(' arglist ')' optconst optfinal optexceptions optabstract optflags optsig ';' premethodcode methodcode virtualcatchercode virtualcallcode  */
#line 3744 "sipgen\\metasrc\\parser.y"
                                                                                                                                                                                     {
            if (notSkipping())
            {
                classDef *cd = currentScope();
                ifaceFileDef *ns_scope;

                /*
                 * If the scope is a namespace then make sure the operator is
                 * handled as a global, but remember it's C++ scope..
                 */
                if (cd != NULL && cd->iff->type == namespace_iface)
                {
                    ns_scope = cd->iff;
                    cd = NULL;
                }
                else
                {
                    ns_scope = NULL;
                }

                applyTypeFlags(currentModule, &(yyvsp[-16].memArg), &(yyvsp[-6].optflags));

                /* Handle the unary '+' and '-' operators. */
                if ((cd != NULL && (yyvsp[-12].signature).nrArgs == 0) || (cd == NULL && (yyvsp[-12].signature).nrArgs == 1))
                {
                    if (strcmp((yyvsp[-14].text), "__add__") == 0)
                        (yyvsp[-14].text) = "__pos__";
                    else if (strcmp((yyvsp[-14].text), "__sub__") == 0)
                        (yyvsp[-14].text) = "__neg__";
                }

                (yyvsp[-12].signature).result = (yyvsp[-16].memArg);

                newFunction(currentSpec, currentModule, cd, ns_scope, NULL,
                        sectionFlags, currentIsStatic, currentIsSignal,
                        currentIsSlot, currentOverIsVirt, (yyvsp[-14].text), &(yyvsp[-12].signature), (yyvsp[-10].number), (yyvsp[-7].number),
                        &(yyvsp[-6].optflags), (yyvsp[-2].codeb), (yyvsp[-1].codeb), (yyvsp[0].codeb), (yyvsp[-8].throwlist), (yyvsp[-5].optsignature), NULL, (yyvsp[-9].number), (yyvsp[-3].codeb));
            }

            currentIsStatic = FALSE;
            currentIsSignal = FALSE;
            currentIsSlot = FALSE;
            currentOverIsVirt = FALSE;
        }
#line 6914 "sipgen\\parser.c"
    break;

  case 460: /* function: TK_OPERATOR cpptype '(' arglist ')' optconst optfinal optexceptions optabstract optflags optsig ';' premethodcode methodcode virtualcatchercode virtualcallcode  */
#line 3788 "sipgen\\metasrc\\parser.y"
                                                                                                                                                                        {
            if (notSkipping())
            {
                char *sname;
                classDef *scope = currentScope();

                if (scope == NULL || (yyvsp[-12].signature).nrArgs != 0)
                    yyerror("Operator casts must be specified in a class and have no arguments");

                applyTypeFlags(currentModule, &(yyvsp[-14].memArg), &(yyvsp[-6].optflags));

                switch ((yyvsp[-14].memArg).atype)
                {
                case defined_type:
                    sname = NULL;
                    break;

                case bool_type:
                case cbool_type:
                case byte_type:
                case sbyte_type:
                case ubyte_type:
                case short_type:
                case ushort_type:
                case int_type:
                case cint_type:
                case uint_type:
                    sname = "__int__";
                    break;

                case long_type:
                case ulong_type:
                case longlong_type:
                case ulonglong_type:
                    sname = "__long__";
                    break;

                case float_type:
                case cfloat_type:
                case double_type:
                case cdouble_type:
                    sname = "__float__";
                    break;

                default:
                    yyerror("Unsupported operator cast");
                }

                if (sname != NULL)
                {
                    (yyvsp[-12].signature).result = (yyvsp[-14].memArg);

                    newFunction(currentSpec, currentModule, scope, NULL, NULL,
                            sectionFlags, currentIsStatic, currentIsSignal,
                            currentIsSlot, currentOverIsVirt, sname, &(yyvsp[-12].signature), (yyvsp[-10].number),
                            (yyvsp[-7].number), &(yyvsp[-6].optflags), (yyvsp[-2].codeb), (yyvsp[-1].codeb), (yyvsp[0].codeb), (yyvsp[-8].throwlist), (yyvsp[-5].optsignature), NULL, (yyvsp[-9].number), (yyvsp[-3].codeb));
                }
                else
                {
                    argList *al;

                    /* Check it doesn't already exist. */
                    for (al = scope->casts; al != NULL; al = al->next)
                        if (compareScopedNames((yyvsp[-14].memArg).u.snd, al->arg.u.snd) == 0)
                            yyerror("This operator cast has already been specified in this class");

                    al = sipMalloc(sizeof (argList));
                    al->arg = (yyvsp[-14].memArg);
                    al->next = scope->casts;

                    scope->casts = al;
                }
            }

            currentIsStatic = FALSE;
            currentIsSignal = FALSE;
            currentIsSlot = FALSE;
            currentOverIsVirt = FALSE;
        }
#line 6998 "sipgen\\parser.c"
    break;

  case 461: /* operatorname: '+'  */
#line 3869 "sipgen\\metasrc\\parser.y"
                        {(yyval.text) = "__add__";}
#line 7004 "sipgen\\parser.c"
    break;

  case 462: /* operatorname: '-'  */
#line 3870 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__sub__";}
#line 7010 "sipgen\\parser.c"
    break;

  case 463: /* operatorname: '*'  */
#line 3871 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__mul__";}
#line 7016 "sipgen\\parser.c"
    break;

  case 464: /* operatorname: '/'  */
#line 3872 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__div__";}
#line 7022 "sipgen\\parser.c"
    break;

  case 465: /* operatorname: '%'  */
#line 3873 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__mod__";}
#line 7028 "sipgen\\parser.c"
    break;

  case 466: /* operatorname: '&'  */
#line 3874 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__and__";}
#line 7034 "sipgen\\parser.c"
    break;

  case 467: /* operatorname: '|'  */
#line 3875 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__or__";}
#line 7040 "sipgen\\parser.c"
    break;

  case 468: /* operatorname: '^'  */
#line 3876 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__xor__";}
#line 7046 "sipgen\\parser.c"
    break;

  case 469: /* operatorname: '<' '<'  */
#line 3877 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__lshift__";}
#line 7052 "sipgen\\parser.c"
    break;

  case 470: /* operatorname: '>' '>'  */
#line 3878 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__rshift__";}
#line 7058 "sipgen\\parser.c"
    break;

  case 471: /* operatorname: '+' '='  */
#line 3879 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__iadd__";}
#line 7064 "sipgen\\parser.c"
    break;

  case 472: /* operatorname: '-' '='  */
#line 3880 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__isub__";}
#line 7070 "sipgen\\parser.c"
    break;

  case 473: /* operatorname: '*' '='  */
#line 3881 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__imul__";}
#line 7076 "sipgen\\parser.c"
    break;

  case 474: /* operatorname: '/' '='  */
#line 3882 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__idiv__";}
#line 7082 "sipgen\\parser.c"
    break;

  case 475: /* operatorname: '%' '='  */
#line 3883 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__imod__";}
#line 7088 "sipgen\\parser.c"
    break;

  case 476: /* operatorname: '&' '='  */
#line 3884 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__iand__";}
#line 7094 "sipgen\\parser.c"
    break;

  case 477: /* operatorname: '|' '='  */
#line 3885 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__ior__";}
#line 7100 "sipgen\\parser.c"
    break;

  case 478: /* operatorname: '^' '='  */
#line 3886 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__ixor__";}
#line 7106 "sipgen\\parser.c"
    break;

  case 479: /* operatorname: '<' '<' '='  */
#line 3887 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__ilshift__";}
#line 7112 "sipgen\\parser.c"
    break;

  case 480: /* operatorname: '>' '>' '='  */
#line 3888 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__irshift__";}
#line 7118 "sipgen\\parser.c"
    break;

  case 481: /* operatorname: '~'  */
#line 3889 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__invert__";}
#line 7124 "sipgen\\parser.c"
    break;

  case 482: /* operatorname: '(' ')'  */
#line 3890 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__call__";}
#line 7130 "sipgen\\parser.c"
    break;

  case 483: /* operatorname: '[' ']'  */
#line 3891 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__getitem__";}
#line 7136 "sipgen\\parser.c"
    break;

  case 484: /* operatorname: '<'  */
#line 3892 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__lt__";}
#line 7142 "sipgen\\parser.c"
    break;

  case 485: /* operatorname: '<' '='  */
#line 3893 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__le__";}
#line 7148 "sipgen\\parser.c"
    break;

  case 486: /* operatorname: '=' '='  */
#line 3894 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__eq__";}
#line 7154 "sipgen\\parser.c"
    break;

  case 487: /* operatorname: '!' '='  */
#line 3895 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__ne__";}
#line 7160 "sipgen\\parser.c"
    break;

  case 488: /* operatorname: '>'  */
#line 3896 "sipgen\\metasrc\\parser.y"
                {(yyval.text) = "__gt__";}
#line 7166 "sipgen\\parser.c"
    break;

  case 489: /* operatorname: '>' '='  */
#line 3897 "sipgen\\metasrc\\parser.y"
                    {(yyval.text) = "__ge__";}
#line 7172 "sipgen\\parser.c"
    break;

  case 490: /* optconst: %empty  */
#line 3900 "sipgen\\metasrc\\parser.y"
            {
            (yyval.number) = FALSE;
        }
#line 7180 "sipgen\\parser.c"
    break;

  case 491: /* optconst: TK_CONST  */
#line 3903 "sipgen\\metasrc\\parser.y"
                 {
            (yyval.number) = TRUE;
        }
#line 7188 "sipgen\\parser.c"
    break;

  case 492: /* optfinal: %empty  */
#line 3908 "sipgen\\metasrc\\parser.y"
            {
            (yyval.number) = FALSE;
        }
#line 7196 "sipgen\\parser.c"
    break;

  case 493: /* optfinal: TK_FINAL  */
#line 3911 "sipgen\\metasrc\\parser.y"
                 {
            (yyval.number) = TRUE;
        }
#line 7204 "sipgen\\parser.c"
    break;

  case 494: /* optabstract: %empty  */
#line 3916 "sipgen\\metasrc\\parser.y"
                {
            (yyval.number) = 0;
        }
#line 7212 "sipgen\\parser.c"
    break;

  case 495: /* optabstract: '=' TK_NUMBER_VALUE  */
#line 3919 "sipgen\\metasrc\\parser.y"
                            {
            if ((yyvsp[0].number) != 0)
                yyerror("Abstract virtual function '= 0' expected");

            (yyval.number) = TRUE;
        }
#line 7223 "sipgen\\parser.c"
    break;

  case 496: /* optflags: %empty  */
#line 3927 "sipgen\\metasrc\\parser.y"
            {
            (yyval.optflags).nrFlags = 0;
        }
#line 7231 "sipgen\\parser.c"
    break;

  case 497: /* optflags: '/' flaglist '/'  */
#line 3930 "sipgen\\metasrc\\parser.y"
                         {
            (yyval.optflags) = (yyvsp[-1].optflags);
        }
#line 7239 "sipgen\\parser.c"
    break;

  case 498: /* flaglist: flag  */
#line 3936 "sipgen\\metasrc\\parser.y"
                 {
            (yyval.optflags).flags[0] = (yyvsp[0].flag);
            (yyval.optflags).nrFlags = 1;
        }
#line 7248 "sipgen\\parser.c"
    break;

  case 499: /* flaglist: flaglist ',' flag  */
#line 3940 "sipgen\\metasrc\\parser.y"
                          {
            /* Check there is room. */

            if ((yyvsp[-2].optflags).nrFlags == MAX_NR_FLAGS)
                yyerror("Too many optional flags");

            (yyval.optflags) = (yyvsp[-2].optflags);

            (yyval.optflags).flags[(yyval.optflags).nrFlags++] = (yyvsp[0].flag);
        }
#line 7263 "sipgen\\parser.c"
    break;

  case 500: /* flag: TK_NAME_VALUE  */
#line 3952 "sipgen\\metasrc\\parser.y"
                      {
            (yyval.flag).ftype = bool_flag;
            (yyval.flag).fname = (yyvsp[0].text);
        }
#line 7272 "sipgen\\parser.c"
    break;

  case 501: /* flag: TK_NAME_VALUE '=' flagvalue  */
#line 3956 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.flag) = (yyvsp[0].flag);
            (yyval.flag).fname = (yyvsp[-2].text);
        }
#line 7281 "sipgen\\parser.c"
    break;

  case 502: /* flagvalue: dottedname  */
#line 3962 "sipgen\\metasrc\\parser.y"
                       {
            (yyval.flag).ftype = (strchr((yyvsp[0].text), '.') != NULL) ? dotted_name_flag : name_flag;
            (yyval.flag).fvalue.sval = (yyvsp[0].text);
        }
#line 7290 "sipgen\\parser.c"
    break;

  case 503: /* flagvalue: TK_NAME_VALUE ':' optnumber '-' optnumber  */
#line 3966 "sipgen\\metasrc\\parser.y"
                                                  {
            apiVersionRangeDef *avd;
            int from, to;

            (yyval.flag).ftype = api_range_flag;

            /* Check that the API is known. */
            if ((avd = findAPI(currentSpec, (yyvsp[-4].text))) == NULL)
                yyerror("unknown API name in API annotation");

            if (inMainModule())
                setIsUsedName(avd->api_name);

            /* Unbounded values are represented by 0. */
            if ((from = (yyvsp[-2].number)) < 0)
                from = 0;

            if ((to = (yyvsp[0].number)) < 0)
                to = 0;

            (yyval.flag).fvalue.aval = convertAPIRange(currentModule, avd->api_name,
                    from, to);
        }
#line 7318 "sipgen\\parser.c"
    break;

  case 504: /* flagvalue: TK_STRING_VALUE  */
#line 3989 "sipgen\\metasrc\\parser.y"
                        {
            (yyval.flag).ftype = string_flag;
            (yyval.flag).fvalue.sval = convertFeaturedString((yyvsp[0].text));
        }
#line 7327 "sipgen\\parser.c"
    break;

  case 505: /* flagvalue: TK_NUMBER_VALUE  */
#line 3993 "sipgen\\metasrc\\parser.y"
                        {
            (yyval.flag).ftype = integer_flag;
            (yyval.flag).fvalue.ival = (yyvsp[0].number);
        }
#line 7336 "sipgen\\parser.c"
    break;

  case 506: /* virtualcallcode: %empty  */
#line 3999 "sipgen\\metasrc\\parser.y"
                 {
            (yyval.codeb) = NULL;
        }
#line 7344 "sipgen\\parser.c"
    break;

  case 507: /* virtualcallcode: TK_VIRTUALCALLCODE codeblock  */
#line 4002 "sipgen\\metasrc\\parser.y"
                                     {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 7352 "sipgen\\parser.c"
    break;

  case 508: /* methodcode: %empty  */
#line 4007 "sipgen\\metasrc\\parser.y"
            {
            (yyval.codeb) = NULL;
        }
#line 7360 "sipgen\\parser.c"
    break;

  case 509: /* methodcode: TK_METHODCODE codeblock  */
#line 4010 "sipgen\\metasrc\\parser.y"
                                {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 7368 "sipgen\\parser.c"
    break;

  case 510: /* premethodcode: %empty  */
#line 4015 "sipgen\\metasrc\\parser.y"
               {
            (yyval.codeb) = NULL;
        }
#line 7376 "sipgen\\parser.c"
    break;

  case 511: /* premethodcode: TK_PREMETHODCODE codeblock  */
#line 4018 "sipgen\\metasrc\\parser.y"
                                   {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 7384 "sipgen\\parser.c"
    break;

  case 512: /* virtualcatchercode: %empty  */
#line 4023 "sipgen\\metasrc\\parser.y"
                    {
            (yyval.codeb) = NULL;
        }
#line 7392 "sipgen\\parser.c"
    break;

  case 513: /* virtualcatchercode: TK_VIRTUALCATCHERCODE codeblock  */
#line 4026 "sipgen\\metasrc\\parser.y"
                                        {
            (yyval.codeb) = (yyvsp[0].codeb);
        }
#line 7400 "sipgen\\parser.c"
    break;

  case 514: /* arglist: rawarglist  */
#line 4031 "sipgen\\metasrc\\parser.y"
                       {
            int a, nrrxcon, nrrxdis, nrslotcon, nrslotdis, nrarray, nrarraysize;

            nrrxcon = nrrxdis = nrslotcon = nrslotdis = nrarray = nrarraysize = 0;

            for (a = 0; a < (yyvsp[0].signature).nrArgs; ++a)
            {
                argDef *ad = &(yyvsp[0].signature).args[a];

                switch (ad -> atype)
                {
                case rxcon_type:
                    ++nrrxcon;
                    break;

                case rxdis_type:
                    ++nrrxdis;
                    break;

                case slotcon_type:
                    ++nrslotcon;
                    break;

                case slotdis_type:
                    ++nrslotdis;
                    break;

                /* Suppress a compiler warning. */
                default:
                    ;
                }

                if (isArray(ad))
                    ++nrarray;

                if (isArraySize(ad))
                    ++nrarraysize;
            }

            if (nrrxcon != nrslotcon || nrrxcon > 1)
                yyerror("SIP_RXOBJ_CON and SIP_SLOT_CON must both be given and at most once");

            if (nrrxdis != nrslotdis || nrrxdis > 1)
                yyerror("SIP_RXOBJ_DIS and SIP_SLOT_DIS must both be given and at most once");

            if (nrarray != nrarraysize || nrarray > 1)
                yyerror("/Array/ and /ArraySize/ must both be given and at most once");

            (yyval.signature) = (yyvsp[0].signature);
        }
#line 7455 "sipgen\\parser.c"
    break;

  case 515: /* rawarglist: %empty  */
#line 4083 "sipgen\\metasrc\\parser.y"
            {
            /* No arguments. */

            (yyval.signature).nrArgs = 0;
        }
#line 7465 "sipgen\\parser.c"
    break;

  case 516: /* rawarglist: argvalue  */
#line 4088 "sipgen\\metasrc\\parser.y"
                 {
            /* The single or first argument. */

            (yyval.signature).args[0] = (yyvsp[0].memArg);
            (yyval.signature).nrArgs = 1;
        }
#line 7476 "sipgen\\parser.c"
    break;

  case 517: /* rawarglist: rawarglist ',' argvalue  */
#line 4094 "sipgen\\metasrc\\parser.y"
                                {
            /* Check that it wasn't ...(,arg...). */
            if ((yyvsp[-2].signature).nrArgs == 0)
                yyerror("First argument of the list is missing");

            /*
             * If this argument has no default value, then the
             * previous one mustn't either.
             */
            if ((yyvsp[0].memArg).defval == NULL && (yyvsp[-2].signature).args[(yyvsp[-2].signature).nrArgs - 1].defval != NULL)
                yyerror("Compulsory argument given after optional argument");

            /* Check there is room. */
            if ((yyvsp[-2].signature).nrArgs == MAX_NR_ARGS)
                yyerror("Internal error - increase the value of MAX_NR_ARGS");

            (yyval.signature) = (yyvsp[-2].signature);

            (yyval.signature).args[(yyval.signature).nrArgs] = (yyvsp[0].memArg);
            (yyval.signature).nrArgs++;
        }
#line 7502 "sipgen\\parser.c"
    break;

  case 518: /* argvalue: TK_SIPSIGNAL optname optflags optassign  */
#line 4117 "sipgen\\metasrc\\parser.y"
                                                    {
            deprecated("SIP_SIGNAL is deprecated\n");
            checkNoAnnos(&(yyvsp[-1].optflags), "SIP_SIGNAL has no annotations");

            (yyval.memArg).atype = signal_type;
            (yyval.memArg).argflags = ARG_IS_CONST;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-2].text));
            (yyval.memArg).defval = (yyvsp[0].valp);

            currentSpec -> sigslots = TRUE;
        }
#line 7519 "sipgen\\parser.c"
    break;

  case 519: /* argvalue: TK_SIPSLOT optname optflags optassign  */
#line 4129 "sipgen\\metasrc\\parser.y"
                                              {
            deprecated("SIP_SLOT is deprecated\n");
            checkNoAnnos(&(yyvsp[-1].optflags), "SIP_SLOT has no annotations");

            (yyval.memArg).atype = slot_type;
            (yyval.memArg).argflags = ARG_IS_CONST;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-2].text));
            (yyval.memArg).defval = (yyvsp[0].valp);

            currentSpec -> sigslots = TRUE;
        }
#line 7536 "sipgen\\parser.c"
    break;

  case 520: /* argvalue: TK_SIPANYSLOT optname optflags optassign  */
#line 4141 "sipgen\\metasrc\\parser.y"
                                                 {
            deprecated("SIP_ANYSLOT is deprecated\n");
            checkNoAnnos(&(yyvsp[-1].optflags), "SIP_ANYSLOT has no annotations");

            (yyval.memArg).atype = anyslot_type;
            (yyval.memArg).argflags = ARG_IS_CONST;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-2].text));
            (yyval.memArg).defval = (yyvsp[0].valp);

            currentSpec -> sigslots = TRUE;
        }
#line 7553 "sipgen\\parser.c"
    break;

  case 521: /* argvalue: TK_SIPRXCON optname optflags  */
#line 4153 "sipgen\\metasrc\\parser.y"
                                     {
            const char *annos[] = {
                "SingleShot",
                NULL
            };

            deprecated("SIP_RXOBJ_CON is deprecated\n");
            checkAnnos(&(yyvsp[0].optflags), annos);

            (yyval.memArg).atype = rxcon_type;
            (yyval.memArg).argflags = 0;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-1].text));

            if (getOptFlag(&(yyvsp[0].optflags), "SingleShot", bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_SINGLE_SHOT;

            currentSpec -> sigslots = TRUE;
        }
#line 7577 "sipgen\\parser.c"
    break;

  case 522: /* argvalue: TK_SIPRXDIS optname optflags  */
#line 4172 "sipgen\\metasrc\\parser.y"
                                     {
            deprecated("SIP_RXOBJ_DIS is deprecated\n");
            checkNoAnnos(&(yyvsp[0].optflags), "SIP_RXOBJ_DIS has no annotations");

            (yyval.memArg).atype = rxdis_type;
            (yyval.memArg).argflags = 0;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-1].text));

            currentSpec -> sigslots = TRUE;
        }
#line 7593 "sipgen\\parser.c"
    break;

  case 523: /* argvalue: TK_SIPSLOTCON '(' arglist ')' optname optflags  */
#line 4183 "sipgen\\metasrc\\parser.y"
                                                       {
            deprecated("SIP_SLOT_CON is deprecated\n");
            checkNoAnnos(&(yyvsp[0].optflags), "SIP_SLOT_CON has no annotations");

            (yyval.memArg).atype = slotcon_type;
            (yyval.memArg).argflags = ARG_IS_CONST;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-1].text));

            memset(&(yyvsp[-3].signature).result, 0, sizeof (argDef));
            (yyvsp[-3].signature).result.atype = void_type;

            (yyval.memArg).u.sa = sipMalloc(sizeof (signatureDef));
            *(yyval.memArg).u.sa = (yyvsp[-3].signature);

            currentSpec -> sigslots = TRUE;
        }
#line 7615 "sipgen\\parser.c"
    break;

  case 524: /* argvalue: TK_SIPSLOTDIS '(' arglist ')' optname optflags  */
#line 4200 "sipgen\\metasrc\\parser.y"
                                                       {
            deprecated("SIP_SLOT_DIS is deprecated\n");
            checkNoAnnos(&(yyvsp[0].optflags), "SIP_SLOT_DIS has no annotations");

            (yyval.memArg).atype = slotdis_type;
            (yyval.memArg).argflags = ARG_IS_CONST;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-1].text));

            memset(&(yyvsp[-3].signature).result, 0, sizeof (argDef));
            (yyvsp[-3].signature).result.atype = void_type;

            (yyval.memArg).u.sa = sipMalloc(sizeof (signatureDef));
            *(yyval.memArg).u.sa = (yyvsp[-3].signature);

            currentSpec -> sigslots = TRUE;
        }
#line 7637 "sipgen\\parser.c"
    break;

  case 525: /* argvalue: TK_QOBJECT optname optflags  */
#line 4217 "sipgen\\metasrc\\parser.y"
                                    {
            deprecated("SIP_QOBJECT is deprecated\n");
            checkNoAnnos(&(yyvsp[0].optflags), "SIP_QOBJECT has no annotations");

            (yyval.memArg).atype = qobject_type;
            (yyval.memArg).argflags = 0;
            (yyval.memArg).nrderefs = 0;
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-1].text));
        }
#line 7651 "sipgen\\parser.c"
    break;

  case 526: /* argvalue: argtype optassign  */
#line 4226 "sipgen\\metasrc\\parser.y"
                          {
            (yyval.memArg) = (yyvsp[-1].memArg);
            (yyval.memArg).defval = (yyvsp[0].valp);
        }
#line 7660 "sipgen\\parser.c"
    break;

  case 527: /* $@18: %empty  */
#line 4233 "sipgen\\metasrc\\parser.y"
                         {currentIsSignal = TRUE;}
#line 7666 "sipgen\\parser.c"
    break;

  case 529: /* $@19: %empty  */
#line 4234 "sipgen\\metasrc\\parser.y"
                       {currentIsSlot = TRUE;}
#line 7672 "sipgen\\parser.c"
    break;

  case 532: /* $@20: %empty  */
#line 4239 "sipgen\\metasrc\\parser.y"
                  {currentIsStatic = TRUE;}
#line 7678 "sipgen\\parser.c"
    break;

  case 537: /* $@21: %empty  */
#line 4249 "sipgen\\metasrc\\parser.y"
                   {currentOverIsVirt = TRUE;}
#line 7684 "sipgen\\parser.c"
    break;

  case 540: /* variable: cpptype TK_NAME_VALUE optflags variable_body ';' optaccesscode optgetcode optsetcode  */
#line 4253 "sipgen\\metasrc\\parser.y"
                                                                                                 {
            if (notSkipping())
            {
                const char *annos[] = {
                    "DocType",
                    "Encoding",
                    "NoSetter",
                    "NoTypeHint",
                    "PyInt",
                    "PyName",
                    "TypeHint",
                    NULL
                };

                checkAnnos(&(yyvsp[-5].optflags), annos);

                if ((yyvsp[-2].codeb) != NULL)
                {
                    if ((yyvsp[-4].variable).access_code != NULL)
                        yyerror("%AccessCode already defined");

                    (yyvsp[-4].variable).access_code = (yyvsp[-2].codeb);

                    deprecated("%AccessCode should be used as a sub-directive");
                }

                if ((yyvsp[-1].codeb) != NULL)
                {
                    if ((yyvsp[-4].variable).get_code != NULL)
                        yyerror("%GetCode already defined");

                    (yyvsp[-4].variable).get_code = (yyvsp[-1].codeb);

                    deprecated("%GetCode should be used as a sub-directive");
                }

                if ((yyvsp[0].codeb) != NULL)
                {
                    if ((yyvsp[-4].variable).set_code != NULL)
                        yyerror("%SetCode already defined");

                    (yyvsp[-4].variable).set_code = (yyvsp[0].codeb);

                    deprecated("%SetCode should be used as a sub-directive");
                }

                newVar(currentSpec, currentModule, (yyvsp[-6].text), currentIsStatic, &(yyvsp[-7].memArg),
                        &(yyvsp[-5].optflags), (yyvsp[-4].variable).access_code, (yyvsp[-4].variable).get_code, (yyvsp[-4].variable).set_code,
                        sectionFlags);
            }

            currentIsStatic = FALSE;
        }
#line 7742 "sipgen\\parser.c"
    break;

  case 541: /* variable_body: %empty  */
#line 4308 "sipgen\\metasrc\\parser.y"
                {
            (yyval.variable).token = 0;
            (yyval.variable).access_code = NULL;
            (yyval.variable).get_code = NULL;
            (yyval.variable).set_code = NULL;
        }
#line 7753 "sipgen\\parser.c"
    break;

  case 542: /* variable_body: '{' variable_body_directives '}'  */
#line 4314 "sipgen\\metasrc\\parser.y"
                                         {
            (yyval.variable) = (yyvsp[-1].variable);
        }
#line 7761 "sipgen\\parser.c"
    break;

  case 544: /* variable_body_directives: variable_body_directives variable_body_directive  */
#line 4320 "sipgen\\metasrc\\parser.y"
                                                         {
            (yyval.variable) = (yyvsp[-1].variable);

            switch ((yyvsp[0].variable).token)
            {
            case TK_ACCESSCODE: (yyval.variable).access_code = (yyvsp[0].variable).access_code; break;
            case TK_GETCODE: (yyval.variable).get_code = (yyvsp[0].variable).get_code; break;
            case TK_SETCODE: (yyval.variable).set_code = (yyvsp[0].variable).set_code; break;
            }
        }
#line 7776 "sipgen\\parser.c"
    break;

  case 545: /* variable_body_directive: ifstart  */
#line 4332 "sipgen\\metasrc\\parser.y"
                                    {
            (yyval.variable).token = TK_IF;
        }
#line 7784 "sipgen\\parser.c"
    break;

  case 546: /* variable_body_directive: ifend  */
#line 4335 "sipgen\\metasrc\\parser.y"
              {
            (yyval.variable).token = TK_END;
        }
#line 7792 "sipgen\\parser.c"
    break;

  case 547: /* variable_body_directive: TK_ACCESSCODE codeblock  */
#line 4338 "sipgen\\metasrc\\parser.y"
                                {
            if (notSkipping())
            {
                (yyval.variable).token = TK_ACCESSCODE;
                (yyval.variable).access_code = (yyvsp[0].codeb);
            }
            else
            {
                (yyval.variable).token = 0;
                (yyval.variable).access_code = NULL;
            }

            (yyval.variable).get_code = NULL;
            (yyval.variable).set_code = NULL;
        }
#line 7812 "sipgen\\parser.c"
    break;

  case 548: /* variable_body_directive: TK_GETCODE codeblock  */
#line 4353 "sipgen\\metasrc\\parser.y"
                             {
            if (notSkipping())
            {
                (yyval.variable).token = TK_GETCODE;
                (yyval.variable).get_code = (yyvsp[0].codeb);
            }
            else
            {
                (yyval.variable).token = 0;
                (yyval.variable).get_code = NULL;
            }

            (yyval.variable).access_code = NULL;
            (yyval.variable).set_code = NULL;
        }
#line 7832 "sipgen\\parser.c"
    break;

  case 549: /* variable_body_directive: TK_SETCODE codeblock  */
#line 4368 "sipgen\\metasrc\\parser.y"
                             {
            if (notSkipping())
            {
                (yyval.variable).token = TK_SETCODE;
                (yyval.variable).set_code = (yyvsp[0].codeb);
            }
            else
            {
                (yyval.variable).token = 0;
                (yyval.variable).set_code = NULL;
            }

            (yyval.variable).access_code = NULL;
            (yyval.variable).get_code = NULL;
        }
#line 7852 "sipgen\\parser.c"
    break;

  case 550: /* cpptype: TK_CONST basetype deref optref  */
#line 4385 "sipgen\\metasrc\\parser.y"
                                           {
            (yyval.memArg) = (yyvsp[-2].memArg);
            add_derefs(&(yyval.memArg), &(yyvsp[-1].memArg));
            (yyval.memArg).argflags |= ARG_IS_CONST | (yyvsp[0].number);
        }
#line 7862 "sipgen\\parser.c"
    break;

  case 551: /* cpptype: basetype deref optref  */
#line 4390 "sipgen\\metasrc\\parser.y"
                              {
            (yyval.memArg) = (yyvsp[-2].memArg);
            add_derefs(&(yyval.memArg), &(yyvsp[-1].memArg));
            (yyval.memArg).argflags |= (yyvsp[0].number);

            /* PyObject * is a synonym for SIP_PYOBJECT. */
            if ((yyvsp[-2].memArg).atype == defined_type && strcmp((yyvsp[-2].memArg).u.snd->name, "PyObject") == 0 && (yyvsp[-2].memArg).u.snd->next == NULL && (yyvsp[-1].memArg).nrderefs == 1 && (yyvsp[0].number) == 0)
            {
                (yyval.memArg).atype = pyobject_type;
                (yyval.memArg).nrderefs = 0;
            }
        }
#line 7879 "sipgen\\parser.c"
    break;

  case 552: /* argtype: cpptype optname optflags  */
#line 4404 "sipgen\\metasrc\\parser.y"
                                     {
            const char *annos[] = {
                "AllowNone",
                "Array",
                "ArraySize",
                "Constrained",
                "DisallowNone",
                "DocType",
                "DocValue",
                "Encoding",
                "GetWrapper",
                "In",
                "KeepReference",
                "NoCopy",
                "Out",
                "PyInt",
                "ResultSize",
                "Transfer",
                "TransferBack",
                "TransferThis",
                "TypeHint",
                "TypeHintIn",
                "TypeHintOut",
                "TypeHintValue",
                NULL
            };

            checkAnnos(&(yyvsp[0].optflags), annos);

            (yyval.memArg) = (yyvsp[-2].memArg);
            (yyval.memArg).name = cacheName(currentSpec, (yyvsp[-1].text));

            handleKeepReference(&(yyvsp[0].optflags), &(yyval.memArg), currentModule);

            if (getAllowNone(&(yyvsp[0].optflags)))
                (yyval.memArg).argflags |= ARG_ALLOW_NONE;

            if (getDisallowNone(&(yyvsp[0].optflags)))
                (yyval.memArg).argflags |= ARG_DISALLOW_NONE;

            if (getOptFlag(&(yyvsp[0].optflags),"GetWrapper",bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_GET_WRAPPER;

            if (getOptFlag(&(yyvsp[0].optflags),"Array",bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_ARRAY;

            if (getOptFlag(&(yyvsp[0].optflags),"ArraySize",bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_ARRAY_SIZE;

            if (getTransfer(&(yyvsp[0].optflags)))
                (yyval.memArg).argflags |= ARG_XFERRED;

            if (getOptFlag(&(yyvsp[0].optflags),"TransferThis",bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_THIS_XFERRED;

            if (getOptFlag(&(yyvsp[0].optflags),"TransferBack",bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_XFERRED_BACK;

            if (getOptFlag(&(yyvsp[0].optflags),"In",bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_IN;

            if (getOptFlag(&(yyvsp[0].optflags),"Out",bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_OUT;

            if (getOptFlag(&(yyvsp[0].optflags), "ResultSize", bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_RESULT_SIZE;

            if (getOptFlag(&(yyvsp[0].optflags), "NoCopy", bool_flag) != NULL)
                (yyval.memArg).argflags |= ARG_NO_COPY;

            if (getOptFlag(&(yyvsp[0].optflags),"Constrained",bool_flag) != NULL)
            {
                (yyval.memArg).argflags |= ARG_CONSTRAINED;

                switch ((yyval.memArg).atype)
                {
                case bool_type:
                    (yyval.memArg).atype = cbool_type;
                    break;

                case int_type:
                    (yyval.memArg).atype = cint_type;
                    break;

                case float_type:
                    (yyval.memArg).atype = cfloat_type;
                    break;

                case double_type:
                    (yyval.memArg).atype = cdouble_type;
                    break;

                /* Suppress a compiler warning. */
                default:
                    ;
                }
            }

            applyTypeFlags(currentModule, &(yyval.memArg), &(yyvsp[0].optflags));
            (yyval.memArg).typehint_value = getTypeHintValue(&(yyvsp[0].optflags));
        }
#line 7985 "sipgen\\parser.c"
    break;

  case 553: /* optref: %empty  */
#line 4507 "sipgen\\metasrc\\parser.y"
        {
            (yyval.number) = 0;
        }
#line 7993 "sipgen\\parser.c"
    break;

  case 554: /* optref: '&'  */
#line 4510 "sipgen\\metasrc\\parser.y"
            {
            if (currentSpec -> genc)
                yyerror("References not allowed in a C module");

            (yyval.number) = ARG_IS_REF;
        }
#line 8004 "sipgen\\parser.c"
    break;

  case 555: /* deref: %empty  */
#line 4518 "sipgen\\metasrc\\parser.y"
        {
            (yyval.memArg).nrderefs = 0;
        }
#line 8012 "sipgen\\parser.c"
    break;

  case 556: /* deref: deref '*' TK_CONST  */
#line 4521 "sipgen\\metasrc\\parser.y"
                           {
            add_new_deref(&(yyval.memArg), &(yyvsp[-2].memArg), TRUE);
        }
#line 8020 "sipgen\\parser.c"
    break;

  case 557: /* deref: deref '*'  */
#line 4524 "sipgen\\metasrc\\parser.y"
                  {
            add_new_deref(&(yyval.memArg), &(yyvsp[-1].memArg), FALSE);
        }
#line 8028 "sipgen\\parser.c"
    break;

  case 558: /* basetype: scopedname  */
#line 4529 "sipgen\\metasrc\\parser.y"
                       {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = defined_type;
            (yyval.memArg).u.snd = (yyvsp[0].scpvalp);

            /* Try and resolve typedefs as early as possible. */
            resolveAnyTypedef(currentSpec, &(yyval.memArg));
        }
#line 8041 "sipgen\\parser.c"
    break;

  case 559: /* basetype: scopedname '<' cpptypelist '>'  */
#line 4537 "sipgen\\metasrc\\parser.y"
                                       {
            templateDef *td;

            td = sipMalloc(sizeof(templateDef));
            td->fqname = (yyvsp[-3].scpvalp);
            td->types = (yyvsp[-1].signature);

            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = template_type;
            (yyval.memArg).u.td = td;
        }
#line 8057 "sipgen\\parser.c"
    break;

  case 560: /* basetype: TK_STRUCT scopedname  */
#line 4548 "sipgen\\metasrc\\parser.y"
                             {
            memset(&(yyval.memArg), 0, sizeof (argDef));

            /* In a C module all structures must be defined. */
            if (currentSpec -> genc)
            {
                (yyval.memArg).atype = defined_type;
                (yyval.memArg).u.snd = (yyvsp[0].scpvalp);
            }
            else
            {
                (yyval.memArg).atype = struct_type;
                (yyval.memArg).u.sname = (yyvsp[0].scpvalp);
            }
        }
#line 8077 "sipgen\\parser.c"
    break;

  case 561: /* basetype: TK_UNSIGNED TK_SHORT  */
#line 4563 "sipgen\\metasrc\\parser.y"
                             {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = ushort_type;
        }
#line 8086 "sipgen\\parser.c"
    break;

  case 562: /* basetype: TK_SHORT  */
#line 4567 "sipgen\\metasrc\\parser.y"
                 {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = short_type;
        }
#line 8095 "sipgen\\parser.c"
    break;

  case 563: /* basetype: TK_UNSIGNED  */
#line 4571 "sipgen\\metasrc\\parser.y"
                    {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = uint_type;
        }
#line 8104 "sipgen\\parser.c"
    break;

  case 564: /* basetype: TK_UNSIGNED TK_INT  */
#line 4575 "sipgen\\metasrc\\parser.y"
                           {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = uint_type;
        }
#line 8113 "sipgen\\parser.c"
    break;

  case 565: /* basetype: TK_INT  */
#line 4579 "sipgen\\metasrc\\parser.y"
               {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = int_type;
        }
#line 8122 "sipgen\\parser.c"
    break;

  case 566: /* basetype: TK_LONG  */
#line 4583 "sipgen\\metasrc\\parser.y"
                {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = long_type;
        }
#line 8131 "sipgen\\parser.c"
    break;

  case 567: /* basetype: TK_UNSIGNED TK_LONG  */
#line 4587 "sipgen\\metasrc\\parser.y"
                            {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = ulong_type;
        }
#line 8140 "sipgen\\parser.c"
    break;

  case 568: /* basetype: TK_LONG TK_LONG  */
#line 4591 "sipgen\\metasrc\\parser.y"
                        {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = longlong_type;
        }
#line 8149 "sipgen\\parser.c"
    break;

  case 569: /* basetype: TK_UNSIGNED TK_LONG TK_LONG  */
#line 4595 "sipgen\\metasrc\\parser.y"
                                    {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = ulonglong_type;
        }
#line 8158 "sipgen\\parser.c"
    break;

  case 570: /* basetype: TK_FLOAT  */
#line 4599 "sipgen\\metasrc\\parser.y"
                 {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = float_type;
        }
#line 8167 "sipgen\\parser.c"
    break;

  case 571: /* basetype: TK_DOUBLE  */
#line 4603 "sipgen\\metasrc\\parser.y"
                  {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = double_type;
        }
#line 8176 "sipgen\\parser.c"
    break;

  case 572: /* basetype: TK_BOOL  */
#line 4607 "sipgen\\metasrc\\parser.y"
                {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = bool_type;
        }
#line 8185 "sipgen\\parser.c"
    break;

  case 573: /* basetype: TK_SIGNED TK_CHAR  */
#line 4611 "sipgen\\metasrc\\parser.y"
                          {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = sstring_type;
        }
#line 8194 "sipgen\\parser.c"
    break;

  case 574: /* basetype: TK_UNSIGNED TK_CHAR  */
#line 4615 "sipgen\\metasrc\\parser.y"
                            {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = ustring_type;
        }
#line 8203 "sipgen\\parser.c"
    break;

  case 575: /* basetype: TK_CHAR  */
#line 4619 "sipgen\\metasrc\\parser.y"
                {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = string_type;
        }
#line 8212 "sipgen\\parser.c"
    break;

  case 576: /* basetype: TK_WCHAR_T  */
#line 4623 "sipgen\\metasrc\\parser.y"
                   {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = wstring_type;
        }
#line 8221 "sipgen\\parser.c"
    break;

  case 577: /* basetype: TK_VOID  */
#line 4627 "sipgen\\metasrc\\parser.y"
                {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = void_type;
        }
#line 8230 "sipgen\\parser.c"
    break;

  case 578: /* basetype: TK_PYOBJECT  */
#line 4631 "sipgen\\metasrc\\parser.y"
                    {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pyobject_type;
        }
#line 8239 "sipgen\\parser.c"
    break;

  case 579: /* basetype: TK_PYTUPLE  */
#line 4635 "sipgen\\metasrc\\parser.y"
                   {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pytuple_type;
        }
#line 8248 "sipgen\\parser.c"
    break;

  case 580: /* basetype: TK_PYLIST  */
#line 4639 "sipgen\\metasrc\\parser.y"
                  {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pylist_type;
        }
#line 8257 "sipgen\\parser.c"
    break;

  case 581: /* basetype: TK_PYDICT  */
#line 4643 "sipgen\\metasrc\\parser.y"
                  {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pydict_type;
        }
#line 8266 "sipgen\\parser.c"
    break;

  case 582: /* basetype: TK_PYCALLABLE  */
#line 4647 "sipgen\\metasrc\\parser.y"
                      {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pycallable_type;
        }
#line 8275 "sipgen\\parser.c"
    break;

  case 583: /* basetype: TK_PYSLICE  */
#line 4651 "sipgen\\metasrc\\parser.y"
                   {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pyslice_type;
        }
#line 8284 "sipgen\\parser.c"
    break;

  case 584: /* basetype: TK_PYTYPE  */
#line 4655 "sipgen\\metasrc\\parser.y"
                  {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pytype_type;
        }
#line 8293 "sipgen\\parser.c"
    break;

  case 585: /* basetype: TK_PYBUFFER  */
#line 4659 "sipgen\\metasrc\\parser.y"
                    {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = pybuffer_type;
        }
#line 8302 "sipgen\\parser.c"
    break;

  case 586: /* basetype: TK_SIPSSIZET  */
#line 4663 "sipgen\\metasrc\\parser.y"
                     {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = ssize_type;
        }
#line 8311 "sipgen\\parser.c"
    break;

  case 587: /* basetype: TK_ELLIPSIS  */
#line 4667 "sipgen\\metasrc\\parser.y"
                    {
            memset(&(yyval.memArg), 0, sizeof (argDef));
            (yyval.memArg).atype = ellipsis_type;
        }
#line 8320 "sipgen\\parser.c"
    break;

  case 588: /* cpptypelist: cpptype  */
#line 4673 "sipgen\\metasrc\\parser.y"
                        {
            /* The single or first type. */

            (yyval.signature).args[0] = (yyvsp[0].memArg);
            (yyval.signature).nrArgs = 1;
        }
#line 8331 "sipgen\\parser.c"
    break;

  case 589: /* cpptypelist: cpptypelist ',' cpptype  */
#line 4679 "sipgen\\metasrc\\parser.y"
                                {
            /* Check there is nothing after an ellipsis. */
            if ((yyvsp[-2].signature).args[(yyvsp[-2].signature).nrArgs - 1].atype == ellipsis_type)
                yyerror("An ellipsis must be at the end of the argument list");

            /* Check there is room. */
            if ((yyvsp[-2].signature).nrArgs == MAX_NR_ARGS)
                yyerror("Internal error - increase the value of MAX_NR_ARGS");

            (yyval.signature) = (yyvsp[-2].signature);

            (yyval.signature).args[(yyval.signature).nrArgs] = (yyvsp[0].memArg);
            (yyval.signature).nrArgs++;
        }
#line 8350 "sipgen\\parser.c"
    break;

  case 590: /* optexceptions: %empty  */
#line 4695 "sipgen\\metasrc\\parser.y"
                {
            (yyval.throwlist) = NULL;
        }
#line 8358 "sipgen\\parser.c"
    break;

  case 591: /* optexceptions: TK_THROW '(' exceptionlist ')'  */
#line 4698 "sipgen\\metasrc\\parser.y"
                                       {
            if (currentSpec->genc)
                yyerror("Exceptions not allowed in a C module");

            (yyval.throwlist) = (yyvsp[-1].throwlist);
        }
#line 8369 "sipgen\\parser.c"
    break;

  case 592: /* exceptionlist: %empty  */
#line 4706 "sipgen\\metasrc\\parser.y"
                {
            /* Empty list so use a blank. */

            (yyval.throwlist) = sipMalloc(sizeof (throwArgs));
            (yyval.throwlist) -> nrArgs = 0;
        }
#line 8380 "sipgen\\parser.c"
    break;

  case 593: /* exceptionlist: scopedname  */
#line 4712 "sipgen\\metasrc\\parser.y"
                   {
            /* The only or first exception. */

            (yyval.throwlist) = sipMalloc(sizeof (throwArgs));
            (yyval.throwlist) -> nrArgs = 1;
            (yyval.throwlist) -> args[0] = findException(currentSpec, (yyvsp[0].scpvalp), FALSE);
        }
#line 8392 "sipgen\\parser.c"
    break;

  case 594: /* exceptionlist: exceptionlist ',' scopedname  */
#line 4719 "sipgen\\metasrc\\parser.y"
                                     {
            /* Check that it wasn't ...(,arg...). */

            if ((yyvsp[-2].throwlist) -> nrArgs == 0)
                yyerror("First exception of throw specifier is missing");

            /* Check there is room. */

            if ((yyvsp[-2].throwlist) -> nrArgs == MAX_NR_ARGS)
                yyerror("Internal error - increase the value of MAX_NR_ARGS");

            (yyval.throwlist) = (yyvsp[-2].throwlist);
            (yyval.throwlist) -> args[(yyval.throwlist) -> nrArgs++] = findException(currentSpec, (yyvsp[0].scpvalp), FALSE);
        }
#line 8411 "sipgen\\parser.c"
    break;


#line 8415 "sipgen\\parser.c"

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

#line 4735 "sipgen\\metasrc\\parser.y"



/*
 * Parse the specification.
 */
void parse(sipSpec *spec, FILE *fp, char *filename, int strict,
        stringList *tsl, stringList *bsl, stringList *xfl, KwArgs kwArgs,
        int protHack)
{
    classTmplDef *tcd;

    /* Initialise the spec. */
 
    memset(spec, 0, sizeof (sipSpec));
    spec->genc = -1;

    currentSpec = spec;
    strictParse = strict;
    backstops = bsl;
    neededQualifiers = tsl;
    excludedQualifiers = xfl;
    currentModule = NULL;
    currentMappedType = NULL;
    currentOverIsVirt = FALSE;
    currentCtorIsExplicit = FALSE;
    currentIsStatic = FALSE;
    currentIsSignal = FALSE;
    currentIsSlot = FALSE;
    currentIsTemplate = FALSE;
    previousFile = NULL;
    stackPtr = 0;
    currentPlatforms = NULL;
    currentScopeIdx = 0;
    sectionFlags = 0;
    defaultKwArgs = kwArgs;
    makeProtPublic = protHack;

    newModule(fp, filename);
    spec->module = currentModule;

    yyparse();

    handleEOF();
    handleEOM();

    /*
     * Go through each template class and remove it from the list of classes.
     */
    for (tcd = spec->classtemplates; tcd != NULL; tcd = tcd->next)
    {
        classDef **cdp;

        for (cdp = &spec->classes; *cdp != NULL; cdp = &(*cdp)->next)
            if (*cdp == tcd->cd)
            {
                ifaceFileDef **ifdp;

                /* Remove the interface file as well. */
                for (ifdp = &spec->ifacefiles; *ifdp != NULL; ifdp = &(*ifdp)->next)
                    if (*ifdp == tcd->cd->iff)
                    {
                        *ifdp = (*ifdp)->next;
                        break;
                    }

                *cdp = (*cdp)->next;
                break;
            }
    }
}


/*
 * Tell the parser that a complete file has now been read.
 */
void parserEOF(const char *name, parserContext *pc)
{
    previousFile = sipStrdup(name);
    currentContext = *pc;
}


/*
 * Append a class definition to a class list if it doesn't already appear.
 * Append is needed specifically for the list of super-classes because the
 * order is important to Python.
 */
void appendToClassList(classList **clp,classDef *cd)
{
    classList *new;

    /* Find the end of the list. */

    while (*clp != NULL)
    {
        if ((*clp) -> cd == cd)
            return;

        clp = &(*clp) -> next;
    }

    new = sipMalloc(sizeof (classList));

    new -> cd = cd;
    new -> next = NULL;

    *clp = new;
}


/*
 * Create a new module for the current specification and make it current.
 */
static void newModule(FILE *fp, const char *filename)
{
    moduleDef *mod;

    parseFile(fp, filename, currentModule, FALSE);

    mod = allocModule();
    mod->file = filename;

    if (currentModule != NULL)
        mod->defexception = currentModule->defexception;

    currentModule = mod;
}


/*
 * Allocate and initialise the memory for a new module.
 */
static moduleDef *allocModule()
{
    moduleDef *newmod, **tailp;

    newmod = sipMalloc(sizeof (moduleDef));

    newmod->defdocstringfmt = raw;
    newmod->encoding = no_type;
    newmod->next_key = -1;

    /*
     * The consolidated module support needs these to be in order that they
     * appeared.
     */
    for (tailp = &currentSpec->modules; *tailp != NULL; tailp = &(*tailp)->next)
        ;

    *tailp = newmod;

    return newmod;
}


/*
 * Switch to parsing a new file.
 */
static void parseFile(FILE *fp, const char *name, moduleDef *prevmod,
        int optional)
{
    parserContext pc;

    pc.filename = name;
    pc.ifdepth = stackPtr;
    pc.prevmod = prevmod;

    if (setInputFile(fp, &pc, optional))
        currentContext = pc;
}


/*
 * Find an interface file, or create a new one.
 */
ifaceFileDef *findIfaceFile(sipSpec *pt, moduleDef *mod, scopedNameDef *fqname,
        ifaceFileType iftype, apiVersionRangeDef *api_range, argDef *ad)
{
    ifaceFileDef *iff, *first_alt = NULL;

    /* See if the name is already used. */

    for (iff = pt->ifacefiles; iff != NULL; iff = iff->next)
    {
        if (compareScopedNames(iff->fqcname, fqname) != 0)
            continue;

        /*
         * If they are both versioned then assume the user knows what they are
         * doing.
         */
        if (iff->api_range != NULL && api_range != NULL && iff->module == mod)
        {
            /* Remember the first of the alternate APIs. */
            if ((first_alt = iff->first_alt) == NULL)
                first_alt = iff;

            break;
        }

        /*
         * They must be the same type except that we allow a class if we want
         * an exception.  This is because we allow classes to be used before
         * they are defined.
         */
        if (iff->type != iftype)
            if (iftype != exception_iface || iff->type != class_iface)
                yyerror("A class, exception, namespace or mapped type has already been defined with the same name");

        /* Ignore an external class declared in another module. */
        if (iftype == class_iface && iff->module != mod)
        {
            classDef *cd;

            for (cd = pt->classes; cd != NULL; cd = cd->next)
                if (cd->iff == iff)
                    break;

            if (cd != NULL && iff->module != NULL && isExternal(cd))
                continue;
        }

        /*
         * If this is a mapped type with the same name defined in a different
         * module, then check that this type isn't the same as any of the
         * mapped types defined in that module.
         */
        if (iftype == mappedtype_iface && iff->module != mod)
        {
            mappedTypeDef *mtd;

            /*
             * This is a bit of a cheat.  With consolidated modules it's
             * possible to have two implementations of a mapped type in
             * different branches of the module hierarchy.  We assume that, if
             * there really are multiple implementations in the same branch,
             * then it will be picked up in a non-consolidated build.
             */
            if (isConsolidated(pt->module))
                continue;

            for (mtd = pt->mappedtypes; mtd != NULL; mtd = mtd->next)
            {
                if (mtd->iff != iff)
                    continue;

                if (ad->atype != template_type ||
                    mtd->type.atype != template_type ||
                    sameBaseType(ad, &mtd->type))
                    yyerror("Mapped type has already been defined in another module");
            }

            /*
             * If we got here then we have a mapped type based on an existing
             * template, but with unique parameters.  We don't want to use
             * interface files from other modules, so skip this one.
             */

            continue;
        }

        /* Ignore a namespace defined in another module. */
        if (iftype == namespace_iface && iff->module != mod)
            continue;

        return iff;
    }

    iff = sipMalloc(sizeof (ifaceFileDef));

    iff->name = cacheName(pt, scopedNameToString(fqname));
    iff->api_range = api_range;

    if (first_alt != NULL)
    {
        iff->first_alt = first_alt;
        iff->next_alt = first_alt->next_alt;

        first_alt->next_alt = iff;
    }
    else
    {
        /* This is the first alternate so point to itself. */
        iff->first_alt = iff;
    }

    /*
     * Note that we assume that the type (ie. class vs. mapped type vs.
     * exception) will be the same across all platforms.
     */
    iff->platforms = currentPlatforms;

    iff->type = iftype;
    iff->ifacenr = -1;
    iff->fqcname = fqname;
    iff->module = NULL;
    iff->hdrcode = NULL;
    iff->used = NULL;
    iff->file_extension = NULL;
    iff->next = pt->ifacefiles;

    pt->ifacefiles = iff;

    return iff;
}


/*
 * Find a class definition in a parse tree.
 */
static classDef *findClass(sipSpec *pt, ifaceFileType iftype,
        apiVersionRangeDef *api_range, scopedNameDef *fqname, int tmpl_arg)
{
    return findClassWithInterface(pt,
            findIfaceFile(pt, currentModule, fqname, iftype, api_range, NULL),
            tmpl_arg);
}


/*
 * Find a class definition given an existing interface file.
 */
static classDef *findClassWithInterface(sipSpec *pt, ifaceFileDef *iff,
        int tmpl_arg)
{
    classDef *cd;

    for (cd = pt->classes; cd != NULL; cd = cd->next)
        if (cd->iff == iff)
        {
            if (isTemplateArg(cd) && !tmpl_arg)
                resetTemplateArg(cd);

            return cd;
        }

    /* Create a new one. */
    cd = sipMalloc(sizeof (classDef));

    if (tmpl_arg)
        setTemplateArg(cd);

    cd->iff = iff;
    cd->pyname = cacheName(pt, classBaseName(cd));
    cd->next = pt->classes;

    pt->classes = cd;

    return cd;
}


/*
 * Add an interface file to an interface file list if it isn't already there.
 */
void appendToIfaceFileList(ifaceFileList **ifflp, ifaceFileDef *iff)
{
    /* Make sure we don't try to add an interface file to its own list. */
    if (&iff->used != ifflp)
    {
        ifaceFileList *iffl;

        while ((iffl = *ifflp) != NULL)
        {
            /* Don't bother if it is already there. */
            if (iffl->iff == iff)
                return;

            ifflp = &iffl -> next;
        }

        iffl = sipMalloc(sizeof (ifaceFileList));

        iffl->iff = iff;
        iffl->next = NULL;

        *ifflp = iffl;
    }
}


/*
 * Find an undefined (or create a new) exception definition in a parse tree.
 */
static exceptionDef *findException(sipSpec *pt, scopedNameDef *fqname, int new)
{
    exceptionDef *xd, **tail;
    ifaceFileDef *iff;
    classDef *cd;

    iff = findIfaceFile(pt, currentModule, fqname, exception_iface, NULL, NULL);

    /* See if it is an existing one. */
    for (xd = pt->exceptions; xd != NULL; xd = xd->next)
        if (xd->iff == iff)
            return xd;

    /*
     * If it is an exception interface file then we have never seen this name
     * before.  We require that exceptions are defined before being used, but
     * don't make the same requirement of classes (for reasons of backwards
     * compatibility).  Therefore the name must be reinterpreted as a (as yet
     * undefined) class.
     */
    if (new)
    {
        if (iff->type == exception_iface)
            cd = NULL;
        else
            yyerror("There is already a class with the same name or the exception has been used before being defined");
    }
    else
    {
        if (iff->type == exception_iface)
            iff->type = class_iface;

        cd = findClassWithInterface(pt, iff, FALSE);
    }

    /* Create a new one. */
    xd = sipMalloc(sizeof (exceptionDef));

    xd->exceptionnr = -1;
    xd->needed = FALSE;
    xd->iff = iff;
    xd->pyname = NULL;
    xd->cd = cd;
    xd->bibase = NULL;
    xd->base = NULL;
    xd->raisecode = NULL;
    xd->next = NULL;

    /* Append it to the list. */
    for (tail = &pt->exceptions; *tail != NULL; tail = &(*tail)->next)
        ;

    *tail = xd;

    return xd;
}


/*
 * Find an undefined (or create a new) class definition in a parse tree.
 */
static classDef *newClass(sipSpec *pt, ifaceFileType iftype,
        apiVersionRangeDef *api_range, scopedNameDef *fqname,
        const char *virt_error_handler, typeHintDef *typehint_in,
        typeHintDef *typehint_out, const char *typehint_value)
{
    int flags;
    classDef *cd, *scope;
    codeBlockList *hdrcode;

    if (sectionFlags & SECT_IS_PRIVATE)
        yyerror("Classes, structs and namespaces must be in the public or protected sections");

    flags = 0;

    if ((scope = currentScope()) != NULL)
    {
        if (sectionFlags & SECT_IS_PROT && !makeProtPublic)
        {
            flags = CLASS_IS_PROTECTED;

            if (scope->iff->type == class_iface)
                setNeedsShadow(scope);
        }

        /* Header code from outer scopes is also included. */
        hdrcode = scope->iff->hdrcode;
    }
    else
        hdrcode = NULL;

    if (pt -> genc)
    {
        /* C structs are always global types. */
        while (fqname -> next != NULL)
            fqname = fqname -> next;

        scope = NULL;
    }

    cd = findClass(pt, iftype, api_range, fqname, FALSE);

    /* Check it hasn't already been defined. */
    if (iftype != namespace_iface && cd->iff->module != NULL)
        yyerror("The struct/class has already been defined");

    /* Complete the initialisation. */
    cd->classflags |= flags;
    cd->ecd = scope;
    cd->iff->module = currentModule;
    cd->virt_error_handler = virt_error_handler;
    cd->typehint_in = typehint_in;
    cd->typehint_out = typehint_out;
    cd->typehint_value = typehint_value;

    if (currentIsTemplate)
        setIsTemplateClass(cd);

    appendCodeBlockList(&cd->iff->hdrcode, hdrcode);

    /* See if it is a namespace extender. */
    if (iftype == namespace_iface)
    {
        classDef *ns;

        for (ns = pt->classes; ns != NULL; ns = ns->next)
        {
            if (ns == cd)
                continue;

            if (ns->iff->type != namespace_iface)
                continue;

            if (compareScopedNames(ns->iff->fqcname, fqname) != 0)
                continue;

            cd->real = ns;

            if (inMainModule())
                ns->iff->first_alt->needed = TRUE;

            break;
        }
    }

    return cd;
}


/*
 * Tidy up after finishing a class definition.
 */
static void finishClass(sipSpec *pt, moduleDef *mod, classDef *cd,
        optFlags *of)
{
    const char *pyname;
    optFlag *flg;

    /* Get the Python name and see if it is different to the C++ name. */
    pyname = getPythonName(mod, of, classBaseName(cd));

    cd->pyname = NULL;
    checkAttributes(pt, mod, cd->ecd, NULL, pyname, FALSE);
    cd->pyname = cacheName(pt, pyname);
    cd->no_typehint = getNoTypeHint(of);

    if ((flg = getOptFlag(of, "Metatype", dotted_name_flag)) != NULL)
        cd->metatype = cacheName(pt, flg->fvalue.sval);

    if ((flg = getOptFlag(of, "Supertype", dotted_name_flag)) != NULL)
        cd->supertype = cacheName(pt, flg->fvalue.sval);

    if (getOptFlag(of, "ExportDerived", bool_flag) != NULL)
        setExportDerived(cd);

    if (getOptFlag(of, "Mixin", bool_flag) != NULL)
        setMixin(cd);

    if ((flg = getOptFlag(of, "FileExtension", string_flag)) != NULL)
        cd->iff->file_extension = flg->fvalue.sval;

    if ((flg = getOptFlag(of, "PyQtFlags", integer_flag)) != NULL)
        cd->pyqt_flags = flg->fvalue.ival;

    if (getOptFlag(of, "PyQtNoQMetaObject", bool_flag) != NULL)
        setPyQtNoQMetaObject(cd);

    if ((flg = getOptFlag(of, "PyQtInterface", string_flag)) != NULL)
        cd->pyqt_interface = flg->fvalue.sval;

    if (isOpaque(cd))
    {
        if (getOptFlag(of, "External", bool_flag) != NULL)
            setIsExternal(cd);
    }
    else
    {
        int seq_might, seq_not, default_to_sequence;
        memberDef *md;

        if (getOptFlag(of, "NoDefaultCtors", bool_flag) != NULL)
            setNoDefaultCtors(cd);

        if (cd -> ctors == NULL)
        {
            if (!noDefaultCtors(cd))
            {
                /* Provide a default ctor. */

                cd->ctors = sipMalloc(sizeof (ctorDef));
 
                cd->ctors->ctorflags = SECT_IS_PUBLIC;
                cd->ctors->pysig.result.atype = void_type;
                cd->ctors->cppsig = &cd->ctors->pysig;

                cd->defctor = cd->ctors;

                setCanCreate(cd);
            }
        }
        else if (cd -> defctor == NULL)
        {
            ctorDef *ct, *last = NULL;

            for (ct = cd -> ctors; ct != NULL; ct = ct -> next)
            {
                if (!isPublicCtor(ct))
                    continue;

                if (ct -> pysig.nrArgs == 0 || ct -> pysig.args[0].defval != NULL)
                {
                    cd -> defctor = ct;
                    break;
                }

                if (last == NULL)
                    last = ct;
            }

            /* The last resort is the first public ctor. */
            if (cd->defctor == NULL)
                cd->defctor = last;
        }

        if (getDeprecated(of))
            setIsDeprecatedClass(cd);

        if (cd->convtocode != NULL && getAllowNone(of))
            setClassHandlesNone(cd);

        if (getOptFlag(of,"Abstract",bool_flag) != NULL)
        {
            setIsAbstractClass(cd);
            setIsIncomplete(cd);
            resetCanCreate(cd);
        }

        /* We assume a public dtor if nothing specific was provided. */
        if (!isDtor(cd))
            setIsPublicDtor(cd);

        if (getOptFlag(of, "DelayDtor", bool_flag) != NULL)
        {
            setIsDelayedDtor(cd);
            setHasDelayedDtors(mod);
        }

        /*
         * There are subtle differences between the add and concat methods and
         * the multiply and repeat methods.  The number versions can have their
         * operands swapped and may return NotImplemented.  If the user has
         * used the /Numeric/ annotation or there are other numeric operators
         * then we use add/multiply.  Otherwise, if the user has used the
         * /Sequence/ annotation or there are indexing operators then we use
         * concat/repeat.
         */
        seq_might = seq_not = FALSE;

        for (md = cd->members; md != NULL; md = md->next)
            switch (md->slot)
            {
            case getitem_slot:
            case setitem_slot:
            case delitem_slot:
                /* This might be a sequence. */
                seq_might = TRUE;
                break;

            case sub_slot:
            case isub_slot:
            case div_slot:
            case idiv_slot:
            case mod_slot:
            case imod_slot:
            case floordiv_slot:
            case ifloordiv_slot:
            case truediv_slot:
            case itruediv_slot:
            case pos_slot:
            case neg_slot:
                /* This is definately not a sequence. */
                seq_not = TRUE;
                break;

            /* Suppress a compiler warning. */
            default:
                ;
            }

        default_to_sequence = (!seq_not && seq_might);

        for (md = cd->members; md != NULL; md = md->next)
        {
            /* Ignore if it is explicitly numeric. */
            if (isNumeric(md))
                continue;

            if (isSequence(md) || default_to_sequence)
                switch (md->slot)
                {
                case add_slot:
                    md->slot = concat_slot;
                    break;

                case iadd_slot:
                    md->slot = iconcat_slot;
                    break;

                case mul_slot:
                    md->slot = repeat_slot;
                    break;

                case imul_slot:
                    md->slot = irepeat_slot;
                    break;

                /* Suppress a compiler warning. */
                default:
                    ;
                }
        }
    }

    if (inMainModule())
    {
        setIsUsedName(cd->iff->name);
        setIsUsedName(cd->pyname);
    }
}


/*
 * Return the encoded name of a template (ie. including its argument types) as
 * a scoped name.
 */
scopedNameDef *encodedTemplateName(templateDef *td)
{
    int a;
    scopedNameDef *snd;

    snd = copyScopedName(td->fqname);

    for (a = 0; a < td->types.nrArgs; ++a)
    {
        char buf[50];
        int flgs;
        scopedNameDef *arg_snd;
        argDef *ad = &td->types.args[a];

        flgs = 0;

        if (isConstArg(ad))
            flgs += 1;

        if (isReference(ad))
            flgs += 2;

        /* We use numbers so they don't conflict with names. */
        sprintf(buf, "%02d%d%d", ad->atype, flgs, ad->nrderefs);

        switch (ad->atype)
        {
        case defined_type:
            arg_snd = copyScopedName(ad->u.snd);
            break;

        case template_type:
            arg_snd = encodedTemplateName(ad->u.td);
            break;

        case struct_type:
            arg_snd = copyScopedName(ad->u.sname);
            break;

        default:
            arg_snd = NULL;
        }

        /*
         * Replace the first element of the argument name with a copy with the
         * encoding prepended.
         */
        if (arg_snd != NULL)
            arg_snd->name = concat(buf, arg_snd->name, NULL);
        else
            arg_snd = text2scopePart(sipStrdup(buf));

        appendScopedName(&snd, arg_snd);
    }

    return snd;
}


/*
 * Create a new mapped type.
 */
static mappedTypeDef *newMappedType(sipSpec *pt, argDef *ad, optFlags *of)
{
    mappedTypeDef *mtd;
    scopedNameDef *snd;
    ifaceFileDef *iff;
    const char *cname;

    /* Check that the type is one we want to map. */
    switch (ad->atype)
    {
    case defined_type:
        snd = ad->u.snd = fullyQualifiedName(ad->u.snd);
        cname = scopedNameTail(snd);
        break;

    case template_type:
        ad->u.td->fqname = fullyQualifiedName(ad->u.td->fqname);
        snd = encodedTemplateName(ad->u.td);
        cname = NULL;
        break;

    case struct_type:
        snd = ad->u.sname = fullyQualifiedName(ad->u.sname);
        cname = scopedNameTail(snd);
        break;

    default:
        yyerror("Invalid type for %MappedType");
    }

    iff = findIfaceFile(pt, currentModule, snd, mappedtype_iface,
            getAPIRange(of), ad);

    /* Check it hasn't already been defined. */
    for (mtd = pt->mappedtypes; mtd != NULL; mtd = mtd->next)
        if (mtd->iff == iff)
        {
            /*
             * We allow types based on the same template but with different
             * arguments.
             */
            if (ad->atype != template_type || sameBaseType(ad, &mtd->type))
                yyerror("Mapped type has already been defined in this module");
        }

    /* The module may not have been set yet. */
    iff->module = currentModule;

    /* Create a new mapped type. */
    mtd = allocMappedType(pt, ad);

    if (cname != NULL)
        mtd->pyname = cacheName(pt, getPythonName(currentModule, of, cname));

    mappedTypeAnnos(mtd, of);

    mtd->iff = iff;
    mtd->next = pt->mappedtypes;

    pt->mappedtypes = mtd;

    if (inMainModule())
    {
        setIsUsedName(mtd->cname);

        if (mtd->pyname)
            setIsUsedName(mtd->pyname);
    }

    return mtd;
}


/*
 * Allocate, initialise and return a mapped type structure.
 */
mappedTypeDef *allocMappedType(sipSpec *pt, argDef *type)
{
    mappedTypeDef *mtd;

    mtd = sipMalloc(sizeof (mappedTypeDef));

    mtd->type = *type;
    mtd->type.argflags = 0;
    mtd->type.nrderefs = 0;

    mtd->cname = cacheName(pt, type2string(&mtd->type));

    /* Keep track of the original definition as it gets copied. */
    mtd->real = mtd;

    return mtd;
}


/*
 * Create a new enum.
 */
static enumDef *newEnum(sipSpec *pt, moduleDef *mod, mappedTypeDef *mt_scope,
        char *name, optFlags *of, int flags, int isscoped)
{
    enumDef *ed, *first_alt, *next_alt;
    classDef *c_scope;
    ifaceFileDef *scope;

    if (mt_scope != NULL)
    {
        scope = mt_scope->iff;
        c_scope = NULL;
    }
    else
    {
        if ((c_scope = currentScope()) != NULL)
            scope = c_scope->iff;
        else
            scope = NULL;
    }

    ed = sipMalloc(sizeof (enumDef));

    /* Assume the enum isn't versioned. */
    first_alt = ed;
    next_alt = NULL;

    if (name != NULL)
    {
        ed->pyname = cacheName(pt, getPythonName(mod, of, name));
        checkAttributes(pt, mod, c_scope, mt_scope, ed->pyname->text, FALSE);

        ed->fqcname = text2scopedName(scope, name);
        ed->cname = cacheName(pt, scopedNameToString(ed->fqcname));

        if (inMainModule())
        {
            setIsUsedName(ed->pyname);
            setIsUsedName(ed->cname);
        }

        /* If the scope is versioned then look for any alternate. */
        if (scope != NULL && scope->api_range != NULL)
        {
            enumDef *alt;

            for (alt = pt->enums; alt != NULL; alt = alt->next)
            {
                if (alt->module != mod || alt->fqcname == NULL)
                    continue;

                if (compareScopedNames(alt->fqcname, ed->fqcname) == 0)
                {
                    first_alt = alt->first_alt;
                    next_alt = first_alt->next_alt;
                    first_alt->next_alt = ed;

                    break;
                }
            }
        }
    }
    else
    {
        ed->pyname = NULL;
        ed->fqcname = NULL;
        ed->cname = NULL;
    }

    if (flags & SECT_IS_PROT)
    {
        if (makeProtPublic)
        {
            flags &= ~SECT_IS_PROT;
            flags |= SECT_IS_PUBLIC;
        }
        else if (c_scope != NULL)
        {
            setNeedsShadow(c_scope);
        }
    }

    ed->enumflags = flags;
    ed->no_typehint = getNoTypeHint(of);
    ed->enumnr = -1;
    ed->ecd = c_scope;
    ed->emtd = mt_scope;
    ed->first_alt = first_alt;
    ed->next_alt = next_alt;
    ed->module = mod;
    ed->members = NULL;
    ed->slots = NULL;
    ed->overs = NULL;
    ed->platforms = currentPlatforms;
    ed->next = pt -> enums;

    pt->enums = ed;

    if (getOptFlag(of, "NoScope", bool_flag) != NULL)
        setIsNoScope(ed);

    if (isscoped)
        setIsScopedEnum(ed);

    return ed;
}


/*
 * Get the type values and (optionally) the type names for substitution in
 * handwritten code.
 */
void appendTypeStrings(scopedNameDef *ename, signatureDef *patt, signatureDef *src, signatureDef *known, scopedNameDef **names, scopedNameDef **values)
{
    int a;

    for (a = 0; a < patt->nrArgs; ++a)
    {
        argDef *pad = &patt->args[a];

        if (pad->atype == defined_type)
        {
            char *nam = NULL, *val;
            argDef *sad;

            /*
             * If the type names are already known then check that this is one
             * of them.
             */
            if (known == NULL)
                nam = scopedNameTail(pad->u.snd);
            else if (pad->u.snd->next == NULL)
            {
                int k;

                for (k = 0; k < known->nrArgs; ++k)
                {
                    /* Skip base types. */
                    if (known->args[k].atype != defined_type)
                        continue;

                    if (strcmp(pad->u.snd->name, known->args[k].u.snd->name) == 0)
                    {
                        nam = pad->u.snd->name;
                        break;
                    }
                }
            }

            if (nam == NULL)
                continue;

            /* Add the name. */
            appendScopedName(names, text2scopePart(nam));

            /*
             * Add the corresponding value.  For defined types we don't want 
             * any indirection or references.
             */
            sad = &src->args[a];

            if (sad->atype == defined_type)
                val = scopedNameToString(sad->u.snd);
            else
                val = type2string(sad);

            /* We do want const. */
            if (isConstArg(sad))
            {
                char *const_val = sipStrdup("const ");

                append(&const_val, val);
                free(val);

                val = const_val;
            }

            appendScopedName(values, text2scopePart(val));
        }
        else if (pad->atype == template_type)
        {
            argDef *sad = &src->args[a];

            /* These checks shouldn't be necessary, but... */
            if (sad->atype == template_type && pad->u.td->types.nrArgs == sad->u.td->types.nrArgs)
                appendTypeStrings(ename, &pad->u.td->types, &sad->u.td->types, known, names, values);
        }
    }
}


/*
 * Convert a type to a string on the heap.  The string will use the minimum
 * whitespace while still remaining valid C++.
 */
static char *type2string(argDef *ad)
{
    int i, on_heap = FALSE;
    int nr_derefs = ad->nrderefs;
    int is_reference = isReference(ad);
    char *s;

    /* Use the original type if possible. */
    if (ad->original_type != NULL && !noTypeName(ad->original_type))
    {
        s = scopedNameToString(ad->original_type->fqname);
        on_heap = TRUE;

        nr_derefs -= ad->original_type->type.nrderefs;

        if (isReference(&ad->original_type->type))
            is_reference = FALSE;
    }
    else
        switch (ad->atype)
        {
        case template_type:
            {
                templateDef *td = ad->u.td;

                s = scopedNameToString(td->fqname);
                append(&s, "<");

                for (i = 0; i < td->types.nrArgs; ++i)
                {
                    char *sub_type = type2string(&td->types.args[i]);

                    if (i > 0)
                        append(&s, ",");

                    append(&s, sub_type);
                    free(sub_type);
                }

                if (s[strlen(s) - 1] == '>')
                    append(&s, " >");
                else
                    append(&s, ">");

                on_heap = TRUE;
                break;
            }

        case struct_type:
            s = scopedNameToString(ad->u.sname);
            on_heap = TRUE;
            break;

        case defined_type:
            s = scopedNameToString(ad->u.snd);
            on_heap = TRUE;
            break;

        case ubyte_type:
        case ustring_type:
            s = "unsigned char";
            break;

        case byte_type:
        case ascii_string_type:
        case latin1_string_type:
        case utf8_string_type:
        case string_type:
            s = "char";
            break;

        case sbyte_type:
        case sstring_type:
            s = "signed char";
            break;

        case wstring_type:
            s = "wchar_t";
            break;

        case ushort_type:
            s = "unsigned short";
            break;

        case short_type:
            s = "short";
            break;

        case uint_type:
            s = "uint";
            break;

        case int_type:
        case cint_type:
            s = "int";
            break;

        case ulong_type:
            s = "unsigned long";
            break;

        case long_type:
            s = "long";
            break;

        case ulonglong_type:
            s = "unsigned long long";
            break;

        case longlong_type:
            s = "long long";
            break;

        case float_type:
        case cfloat_type:
            s = "float";
            break;

        case double_type:
        case cdouble_type:
            s = "double";
            break;

        case bool_type:
        case cbool_type:
            s = "bool";
            break;

        case void_type:
            s = "void";
            break;

        case capsule_type:
            s = "void *";
            break;

        default:
            fatal("Unsupported type argument to type2string(): %d\n", ad->atype);
        }

    /* Make sure the string is on the heap. */
    if (!on_heap)
        s = sipStrdup(s);

    while (nr_derefs-- > 0)
        append(&s, "*");

    if (is_reference)
        append(&s, "&");

    return s;
}


/*
 * Remove any explicit global scope.
 */
scopedNameDef *removeGlobalScope(scopedNameDef *snd)
{
    return ((snd != NULL && snd->name[0] == '\0') ? snd->next : snd);
}


/*
 * Convert a scoped name to a string on the heap.
 */
static char *scopedNameToString(scopedNameDef *name)
{
    static const char scope_string[] = "::";
    size_t len;
    scopedNameDef *snd;
    char *s, *dp;

    /*
     * We don't want the global scope (which probably should always be there,
     * but we check anyway).
     */
    name = removeGlobalScope(name);

    /* Work out the length of buffer needed. */
    len = 0;

    for (snd = name; snd != NULL; snd = snd->next)
    {
        len += strlen(snd->name);

        if (snd->next != NULL)
        {
            /* Ignore the encoded part of template names. */
            if (isdigit(snd->next->name[0]))
                break;

            len += strlen(scope_string);
        }
    }

    /* Allocate and populate the buffer. */
    dp = s = sipMalloc(len + 1);

    for (snd = name; snd != NULL; snd = snd->next)
    {
        strcpy(dp, snd->name);
        dp += strlen(snd->name);

        if (snd->next != NULL)
        {
            /* Ignore the encoded part of template names. */
            if (isdigit(snd->next->name[0]))
                break;

            strcpy(dp, scope_string);
            dp += strlen(scope_string);
        }
    }

    return s;
}


/*
 * Instantiate a class template.
 */
static void instantiateClassTemplate(sipSpec *pt, moduleDef *mod,
        classDef *scope, scopedNameDef *fqname, classTmplDef *tcd,
        templateDef *td, const char *pyname, int use_template_name,
        docstringDef *docstring)
{
    scopedNameDef *type_names, *type_values;
    classDef *cd;
    ctorDef *oct, **cttail;
    argDef *ad;
    ifaceFileList *iffl, **used;
    classList *cl;

    type_names = type_values = NULL;
    appendTypeStrings(classFQCName(tcd->cd), &tcd->sig, &td->types, NULL, &type_names, &type_values);

    /*
     * Add a mapping from the template name to the instantiated name.  If we
     * have got this far we know there is room for it.
     */
    ad = &tcd->sig.args[tcd->sig.nrArgs++];
    memset(ad, 0, sizeof (argDef));
    ad->atype = defined_type;
    ad->u.snd = classFQCName(tcd->cd);

    appendScopedName(&type_names, text2scopePart(scopedNameTail(classFQCName(tcd->cd))));
    appendScopedName(&type_values, text2scopePart(scopedNameToString(fqname)));

    /* Create the new class. */
    cd = sipMalloc(sizeof (classDef));

    /* Start with a shallow copy. */
    *cd = *tcd->cd;

    if (docstring != NULL)
        cd->docstring = docstring;

    resetIsTemplateClass(cd);
    cd->pyname = cacheName(pt, pyname);
    cd->td = td;

    if (use_template_name)
        setUseTemplateName(cd);

    /* Handle the interface file. */
    cd->iff = findIfaceFile(pt, mod, fqname, class_iface,
            (scope != NULL ? scope->iff->api_range : NULL), NULL);
    cd->iff->module = mod;

    appendCodeBlockList(&cd->iff->hdrcode, tcd->cd->iff->hdrcode);

    /* Make a copy of the used list and add the enclosing scope. */
    used = &cd->iff->used;

    for (iffl = tcd->cd->iff->used; iffl != NULL; iffl = iffl->next)
        appendToIfaceFileList(used, iffl->iff);

    /* Include any scope header code. */
    if (scope != NULL)
        appendCodeBlockList(&cd->iff->hdrcode, scope->iff->hdrcode);

    if (inMainModule())
    {
        setIsUsedName(cd->iff->name);
        setIsUsedName(cd->pyname);
    }

    cd->ecd = currentScope();

    /* Handle any type hints. */
    if (cd->typehint_in != NULL)
        cd->typehint_in = newTypeHint(
                templateString(cd->typehint_in->raw_hint, type_names,
                        type_values));

    if (cd->typehint_out != NULL)
        cd->typehint_out = newTypeHint(
                templateString(cd->typehint_out->raw_hint, type_names,
                        type_values));

    /* Handle the super-classes. */
    for (cl = cd->supers; cl != NULL; cl = cl->next)
    {
        int a;
        scopedNameDef *unscoped;

        unscoped = removeGlobalScope(cl->cd->iff->fqcname);

        /* Ignore defined or scoped classes. */
        if (cl->cd->iff->module != NULL || unscoped->next != NULL)
            continue;

        for (a = 0; a < tcd->sig.nrArgs - 1; ++a)
            if (strcmp(unscoped->name, scopedNameTail(tcd->sig.args[a].u.snd)) == 0)
            {
                argDef *tad = &td->types.args[a];
                classDef *icd;

                if (tad->atype == defined_type)
                    icd = findClass(pt, class_iface, NULL, tad->u.snd, FALSE);
                else if (tad->atype == class_type)
                    icd = tad->u.cd;
                else
                    fatal("Template argument %s must expand to a class\n",
                            unscoped->name);

                cl->cd = icd;
            }
    }

    /* Handle the enums. */
    instantiateTemplateEnums(pt, tcd, td, cd, used, type_names, type_values);

    /* Handle the variables. */
    instantiateTemplateVars(pt, tcd, td, cd, used, type_names, type_values);

    /* Handle the typedefs. */
    instantiateTemplateTypedefs(pt, tcd, td, cd, type_names, type_values);

    /* Handle the ctors. */
    cd->ctors = NULL;
    cttail = &cd->ctors;

    for (oct = tcd->cd->ctors; oct != NULL; oct = oct->next)
    {
        ctorDef *nct = sipMalloc(sizeof (ctorDef));

        /* Start with a shallow copy. */
        *nct = *oct;

        templateSignature(&nct->pysig, FALSE, tcd, td, cd, type_names,
                type_values);

        if (oct->cppsig == NULL)
            nct->cppsig = NULL;
        else if (oct->cppsig == &oct->pysig)
            nct->cppsig = &nct->pysig;
        else
        {
            nct->cppsig = sipMalloc(sizeof (signatureDef));

            *nct->cppsig = *oct->cppsig;

            templateSignature(nct->cppsig, FALSE, tcd, td, cd, type_names,
                    type_values);
        }

        nct->methodcode = templateCode(pt, used, nct->methodcode, type_names, type_values);
        nct->premethodcode = templateCode(pt, used, nct->premethodcode, type_names, type_values);

        nct->next = NULL;
        *cttail = nct;
        cttail = &nct->next;

        /* Handle the default ctor. */
        if (tcd->cd->defctor == oct)
            cd->defctor = nct;
    }

    cd->dealloccode = templateCode(pt, used, cd->dealloccode, type_names, type_values);
    cd->dtorcode = templateCode(pt, used, cd->dtorcode, type_names, type_values);

    /* Handle the methods. */
    cd->members = instantiateTemplateMethods(tcd->cd->members, mod);
    cd->overs = instantiateTemplateOverloads(pt, tcd->cd->overs,
            tcd->cd->members, cd->members, tcd, td, cd, used, type_names,
            type_values);

    cd->cppcode = templateCode(pt, used, cd->cppcode, type_names, type_values);
    cd->iff->hdrcode = templateCode(pt, used, cd->iff->hdrcode, type_names, type_values);
    cd->convtosubcode = templateCode(pt, used, cd->convtosubcode, type_names, type_values);
    cd->convtocode = templateCode(pt, used, cd->convtocode, type_names, type_values);
    cd->travcode = templateCode(pt, used, cd->travcode, type_names, type_values);
    cd->clearcode = templateCode(pt, used, cd->clearcode, type_names, type_values);
    cd->getbufcode = templateCode(pt, used, cd->getbufcode, type_names, type_values);
    cd->releasebufcode = templateCode(pt, used, cd->releasebufcode, type_names, type_values);
    cd->readbufcode = templateCode(pt, used, cd->readbufcode, type_names, type_values);
    cd->writebufcode = templateCode(pt, used, cd->writebufcode, type_names, type_values);
    cd->segcountcode = templateCode(pt, used, cd->segcountcode, type_names, type_values);
    cd->charbufcode = templateCode(pt, used, cd->charbufcode, type_names, type_values);
    cd->instancecode = templateCode(pt, used, cd->instancecode, type_names, type_values);
    cd->picklecode = templateCode(pt, used, cd->picklecode, type_names, type_values);
    cd->finalcode = templateCode(pt, used, cd->finalcode, type_names, type_values);
    cd->typehintcode = templateCode(pt, used, cd->typehintcode, type_names, type_values);
    cd->next = pt->classes;

    pt->classes = cd;

    tcd->sig.nrArgs--;

    freeScopedName(type_names);
    freeScopedName(type_values);
}


/*
 * Instantiate the methods of a template class.
 */
static memberDef *instantiateTemplateMethods(memberDef *tmd, moduleDef *mod)
{
    memberDef *md, *methods, **mdtail;

    methods = NULL;
    mdtail = &methods;

    for (md = tmd; md != NULL; md = md->next)
    {
        memberDef *nmd = sipMalloc(sizeof (memberDef));

        /* Start with a shallow copy. */
        *nmd = *md;

        nmd->module = mod;

        if (inMainModule())
            setIsUsedName(nmd->pyname);

        nmd->next = NULL;
        *mdtail = nmd;
        mdtail = &nmd->next;
    }

    return methods;
}


/*
 * Instantiate the overloads of a template class.
 */
static overDef *instantiateTemplateOverloads(sipSpec *pt, overDef *tod,
        memberDef *tmethods, memberDef *methods, classTmplDef *tcd,
        templateDef *td, classDef *cd, ifaceFileList **used,
        scopedNameDef *type_names, scopedNameDef *type_values)
{
    overDef *od, *overloads, **odtail;

    overloads = NULL;
    odtail = &overloads;

    for (od = tod; od != NULL; od = od->next)
    {
        overDef *nod = sipMalloc(sizeof (overDef));
        memberDef *nmd, *omd;

        /* Start with a shallow copy. */
        *nod = *od;

        for (nmd = methods, omd = tmethods; omd != NULL; omd = omd->next, nmd = nmd->next)
            if (omd == od->common)
            {
                nod->common = nmd;
                break;
            }

        templateSignature(&nod->pysig, TRUE, tcd, td, cd, type_names,
                type_values);

        if (od->cppsig == &od->pysig)
            nod->cppsig = &nod->pysig;
        else
        {
            nod->cppsig = sipMalloc(sizeof (signatureDef));

            *nod->cppsig = *od->cppsig;

            templateSignature(nod->cppsig, TRUE, tcd, td, cd, type_names,
                    type_values);
        }

        nod->methodcode = templateCode(pt, used, nod->methodcode, type_names, type_values);
        nod->premethodcode = templateCode(pt, used, nod->premethodcode, type_names, type_values);
        nod->virtcallcode = templateCode(pt, used, nod->virtcallcode, type_names, type_values);
        nod->virtcode = templateCode(pt, used, nod->virtcode, type_names, type_values);

        nod->next = NULL;
        *odtail = nod;
        odtail = &nod->next;
    }

    return overloads;
}


/*
 * Instantiate the enums of a template class.
 */
static void instantiateTemplateEnums(sipSpec *pt, classTmplDef *tcd,
        templateDef *td, classDef *cd, ifaceFileList **used,
        scopedNameDef *type_names, scopedNameDef *type_values)
{
    enumDef *ted;
    moduleDef *mod = cd->iff->module;

    for (ted = pt->enums; ted != NULL; ted = ted->next)
        if (ted->ecd == tcd->cd)
        {
            enumDef *ed;
            enumMemberDef *temd;

            ed = sipMalloc(sizeof (enumDef));

            /* Start with a shallow copy. */
            *ed = *ted;

            if (ed->fqcname != NULL)
            {
                ed->fqcname = text2scopedName(cd->iff,
                        scopedNameTail(ed->fqcname));
                ed->cname = cacheName(pt, scopedNameToString(ed->fqcname));
            }

            if (inMainModule())
            {
                if (ed->pyname != NULL)
                    setIsUsedName(ed->pyname);

                if (ed->cname != NULL)
                    setIsUsedName(ed->cname);
            }

            ed->ecd = cd;
            ed->first_alt = ed;
            ed->module = mod;
            ed->members = NULL;

            for (temd = ted->members; temd != NULL; temd = temd->next)
            {
                enumMemberDef *emd;

                emd = sipMalloc(sizeof (enumMemberDef));

                /* Start with a shallow copy. */
                *emd = *temd;
                emd->ed = ed;

                emd->next = ed->members;
                ed->members = emd;
            }

            ed->slots = instantiateTemplateMethods(ted->slots, mod);
            ed->overs = instantiateTemplateOverloads(pt, ted->overs,
                    ted->slots, ed->slots, tcd, td, cd, used, type_names,
                    type_values);

            ed->next = pt->enums;
            pt->enums = ed;
        }
}


/*
 * Instantiate the variables of a template class.
 */
static void instantiateTemplateVars(sipSpec *pt, classTmplDef *tcd,
        templateDef *td, classDef *cd, ifaceFileList **used,
        scopedNameDef *type_names, scopedNameDef *type_values)
{
    varDef *tvd;

    for (tvd = pt->vars; tvd != NULL; tvd = tvd->next)
        if (tvd->ecd == tcd->cd)
        {
            varDef *vd;

            vd = sipMalloc(sizeof (varDef));

            /* Start with a shallow copy. */
            *vd = *tvd;

            if (inMainModule())
                setIsUsedName(vd->pyname);

            vd->fqcname = text2scopedName(cd->iff,
                    scopedNameTail(vd->fqcname));
            vd->ecd = cd;
            vd->module = cd->iff->module;

            templateType(&vd->type, tcd, td, cd, type_names, type_values);

            vd->accessfunc = templateCode(pt, used, vd->accessfunc, type_names, type_values);
            vd->getcode = templateCode(pt, used, vd->getcode, type_names, type_values);
            vd->setcode = templateCode(pt, used, vd->setcode, type_names, type_values);

            addVariable(pt, vd);
        }
}


/*
 * Instantiate the typedefs of a template class.
 */
static void instantiateTemplateTypedefs(sipSpec *pt, classTmplDef *tcd,
        templateDef *td, classDef *cd, scopedNameDef *type_names,
        scopedNameDef *type_values)
{
    typedefDef *tdd;

    for (tdd = pt->typedefs; tdd != NULL; tdd = tdd->next)
    {
        typedefDef *new_tdd;

        if (tdd->ecd != tcd->cd)
            continue;

        new_tdd = sipMalloc(sizeof (typedefDef));

        /* Start with a shallow copy. */
        *new_tdd = *tdd;

        new_tdd->fqname = text2scopedName(cd->iff,
                scopedNameTail(new_tdd->fqname));
        new_tdd->ecd = cd;
        new_tdd->module = cd->iff->module;

        templateType(&new_tdd->type, tcd, td, cd, type_names, type_values);

        addTypedef(pt, new_tdd);
    }
}


/*
 * Replace any template arguments in a signature.
 */
static void templateSignature(signatureDef *sd, int result, classTmplDef *tcd,
        templateDef *td, classDef *ncd, scopedNameDef *type_names,
        scopedNameDef *type_values)
{
    int a;

    if (result)
        templateType(&sd->result, tcd, td, ncd, type_names, type_values);

    for (a = 0; a < sd->nrArgs; ++a)
        templateType(&sd->args[a], tcd, td, ncd, type_names, type_values);
}


/*
 * Replace any template arguments in a type.
 */
static void templateType(argDef *ad, classTmplDef *tcd, templateDef *td,
        classDef *ncd, scopedNameDef *type_names, scopedNameDef *type_values)
{
    int a;
    char *name;

    /* Descend into any sub-templates. */
    if (ad->atype == template_type)
    {
        templateDef *new_td = sipMalloc(sizeof (templateDef));

        /* Make a deep copy of the template definition. */
        *new_td = *ad->u.td;
        ad->u.td = new_td;

        templateSignature(&ad->u.td->types, FALSE, tcd, td, ncd, type_names,
                type_values);

        return;
    }

    /* Handle any default value. */
    if (ad->defval != NULL && ad->defval->vtype == fcall_value)
    {
        /*
         * We only handle the subset where the value is an function call, ie. a
         * template ctor.
         */
        valueDef *vd = ad->defval;

        if (vd->vtype == fcall_value && vd->u.fcd->type.atype == defined_type)
        {
            valueDef *new_vd;
            fcallDef *fcd;
            scopedNameDef *snd, **tailp;

            fcd = sipMalloc(sizeof (fcallDef));
            *fcd = *vd->u.fcd;

            tailp = &fcd->type.u.snd;
            for (snd = vd->u.fcd->type.u.snd; snd != NULL; snd = snd->next)
            {
                *tailp = text2scopePart(
                        templateString(snd->name, type_names, type_values));
                tailp = &(*tailp)->next;
            }

            new_vd = sipMalloc(sizeof (valueDef));
            new_vd->vtype = fcall_value;
            new_vd->u.fcd = fcd;

            ad->defval = new_vd;
        }
    }

    /* Handle any type hints. */
    if (ad->typehint_in != NULL)
        ad->typehint_in = newTypeHint(
                templateString(ad->typehint_in->raw_hint, type_names,
                        type_values));

    if (ad->typehint_out != NULL)
        ad->typehint_out = newTypeHint(
                templateString(ad->typehint_out->raw_hint, type_names,
                        type_values));

    /* Ignore if it isn't an unscoped name. */
    if (ad->atype != defined_type || ad->u.snd->next != NULL)
        return;

    name = ad->u.snd->name;

    for (a = 0; a < tcd->sig.nrArgs - 1; ++a)
        if (strcmp(name, scopedNameTail(tcd->sig.args[a].u.snd)) == 0)
        {
            argDef *tad = &td->types.args[a];

            ad->atype = tad->atype;

            /* We take the constrained flag from the real type. */
            resetIsConstrained(ad);

            if (isConstrained(tad))
                setIsConstrained(ad);

            ad->u = tad->u;

            return;
        }

    /* Handle the class name itself. */
    if (strcmp(name, scopedNameTail(classFQCName(tcd->cd))) == 0)
    {
        ad->atype = class_type;
        ad->u.cd = ncd;
        ad->original_type = NULL;
    }
}


/*
 * Replace any template arguments in a literal code block.
 */
codeBlockList *templateCode(sipSpec *pt, ifaceFileList **used,
        codeBlockList *ocbl, scopedNameDef *names, scopedNameDef *values)
{
    codeBlockList *ncbl = NULL;

    while (ocbl != NULL)
    {
        char *at = ocbl->block->frag;
        int start_of_line = TRUE;

        do
        {
            char *from = at, *first = NULL;
            codeBlock *cb;
            scopedNameDef *nam, *val, *nam_first, *val_first;

            /* Suppress a compiler warning. */
            val_first = NULL;

            /*
             * Don't do any substitution in lines that appear to be
             * preprocessor directives.  This prevents #include'd file names
             * being broken.
             */
            if (start_of_line)
            {
                /* Strip leading whitespace. */
                while (isspace(*from))
                    ++from;

                if (*from == '#')
                {
                    /* Skip to the end of the line. */
                    do
                        ++from;
                    while (*from != '\n' && *from != '\0');
                }
                else
                {
                    start_of_line = FALSE;
                }
            }

            /*
             * Go through the rest of this fragment looking for each of the
             * types and the name of the class itself.
             */
            nam = names;
            val = values;

            while (nam != NULL && val != NULL)
            {
                char *cp;

                if ((cp = strstr(from, nam->name)) != NULL)
                    if (first == NULL || first > cp)
                    {
                        nam_first = nam;
                        val_first = val;
                        first = cp;
                    }

                nam = nam->next;
                val = val->next;
            }

            /* Create the new fragment. */
            cb = sipMalloc(sizeof (codeBlock));

            if (at == ocbl->block->frag)
            {
                cb->filename = ocbl->block->filename;
                cb->linenr = ocbl->block->linenr;
            }
            else
                cb->filename = NULL;

            appendCodeBlock(&ncbl, cb);

            /* See if anything was found. */
            if (first == NULL)
            {
                /* We can just point to this. */
                cb->frag = at;

                /* All done with this one. */
                at = NULL;
            }
            else
            {
                static char *gen_names[] = {
                    "sipType_",
                    "sipClass_",
                    "sipEnum_",
                    "sipException_",
                    NULL
                };

                char *dp, *sp, **gn;
                int genname = FALSE;

                /*
                 * If the context in which the text is used is in the name of a
                 * SIP generated object then translate any "::" scoping to "_"
                 * and remove any const.
                 */
                for (gn = gen_names; *gn != NULL; ++gn)
                    if (search_back(first, at, *gn))
                    {
                        addUsedFromCode(pt, used, val_first->name);
                        genname = TRUE;
                        break;
                    }

                /* Fragment the fragment. */
                cb->frag = sipMalloc(first - at + strlen(val_first->name) + 1);

                strncpy(cb->frag, at, first - at);

                dp = &cb->frag[first - at];
                sp = val_first->name;

                if (genname)
                {
                    char gch;

                    if (strlen(sp) > 6 && strncmp(sp, "const ", 6) == 0)
                        sp += 6;

                    while ((gch = *sp++) != '\0')
                        if (gch == ':' && *sp == ':')
                        {
                            *dp++ = '_';
                            ++sp;
                        }
                        else
                            *dp++ = gch;

                    *dp = '\0';
                }
                else
                    strcpy(dp, sp);

                /* Move past the replaced text. */
                at = first + strlen(nam_first->name);

                if (*at == '\n')
                    start_of_line = TRUE;
            }
        }
        while (at != NULL && *at != '\0');

        ocbl = ocbl->next;
    }

    return ncbl;
}


/*
 * Return TRUE if the text at the end of a string matches the target string.
 */
static int search_back(const char *end, const char *start, const char *target)
{
    size_t tlen = strlen(target);

    if (start + tlen >= end)
        return FALSE;

    return (strncmp(end - tlen, target, tlen) == 0);
}


/*
 * Add any needed interface files based on handwritten code.
 */
static void addUsedFromCode(sipSpec *pt, ifaceFileList **used, const char *sname)
{
    ifaceFileDef *iff;
    enumDef *ed;

    for (iff = pt->ifacefiles; iff != NULL; iff = iff->next)
    {
        if (iff->type != class_iface && iff->type != exception_iface)
            continue;

        if (sameName(iff->fqcname, sname))
        {
            appendToIfaceFileList(used, iff);
            return;
        }
    }

    for (ed = pt->enums; ed != NULL; ed = ed->next)
    {
        if (ed->ecd == NULL)
            continue;

        if (sameName(ed->fqcname, sname))
        {
            appendToIfaceFileList(used, ed->ecd->iff);
            return;
        }
    }
}


/*
 * Compare a scoped name with its string equivalent.
 */
static int sameName(scopedNameDef *snd, const char *sname)
{
    /* Handle any explicit scopes. */
    if (sname[0] == ':' && sname[1] == ':')
    {
        if (snd->name[0] != '\0')
            return FALSE;

        sname += 2;
    }

    snd = removeGlobalScope(snd);

    while (snd != NULL && *sname != '\0')
    {
        const char *sp = snd->name;

        while (*sp != '\0' && *sname != ':' && *sname != '\0')
            if (*sp++ != *sname++)
                return FALSE;

        if (*sp != '\0' || (*sname != ':' && *sname != '\0'))
            return FALSE;

        snd = snd->next;

        if (*sname == ':')
            sname += 2;
    }

    return (snd == NULL && *sname == '\0');
}


/*
 * Compare a (possibly) relative scoped name with a fully qualified scoped name
 * while taking the current scope into account.
 */
static int foundInScope(scopedNameDef *fq_name, scopedNameDef *rel_name)
{
    classDef *scope;

    for (scope = currentScope(); scope != NULL; scope = scope->ecd)
    {
        scopedNameDef *snd;
        int found;

        snd = copyScopedName(classFQCName(scope));
        appendScopedName(&snd, copyScopedName(rel_name));

        found = (compareScopedNames(fq_name, snd) == 0);

        freeScopedName(snd);

        if (found)
            return TRUE;
    }

    return compareScopedNames(fq_name, rel_name) == 0;
}


/*
 * Create a new typedef.
 */
static void newTypedef(sipSpec *pt, moduleDef *mod, char *name, argDef *type,
        optFlags *optflgs, docstringDef *docstring)
{
    int no_type_name;
    typedefDef *td;
    scopedNameDef *fqname;
    classDef *scope;

    scope = currentScope();
    fqname = text2scopedName((scope != NULL ? scope->iff : NULL), name);
    no_type_name = (getOptFlag(optflgs, "NoTypeName", bool_flag) != NULL);

    /* See if we are instantiating a template class. */
    if (type->atype == template_type)
    {
        classTmplDef *tcd;
        templateDef *td = type->u.td;

        for (tcd = pt->classtemplates; tcd != NULL; tcd = tcd->next)
            if (foundInScope(tcd->cd->iff->fqcname, td->fqname) &&
                sameTemplateSignature(&tcd->sig, &td->types, FALSE))
            {
                instantiateClassTemplate(pt, mod, scope, fqname, tcd, td,
                        getPythonName(mod, optflgs, name), no_type_name,
                        docstring);

                /* All done. */
                return;
            }
    }

    td = sipMalloc(sizeof (typedefDef));

    td->tdflags = 0;
    td->fqname = fqname;
    td->ecd = scope;
    td->module = mod;
    td->platforms = currentPlatforms;
    td->type = *type;

    if (getOptFlag(optflgs, "Capsule", bool_flag) != NULL)
    {
        /* Make sure the type is void *. */
        if (type->atype != void_type || type->nrderefs != 1 || isConstArg(type) || isReference(type))
        {
            fatalScopedName(fqname);
            fatal(" must be a void* if /Capsule/ is specified\n");
        }

        td->type.atype = capsule_type;
        td->type.nrderefs = 0;
        td->type.u.cap = fqname;
    }

    if (no_type_name)
        setNoTypeName(td);

    addTypedef(pt, td);
}


/*
 * Add a typedef to the list so that the list remains sorted.
 */
static void addTypedef(sipSpec *pt, typedefDef *tdd)
{
    typedefDef **tdp;

    /*
     * Check it doesn't already exist (with a strict parse) and find the
     * position in the sorted list where it should be put.
     */
    for (tdp = &pt->typedefs; *tdp != NULL; tdp = &(*tdp)->next)
    {
        int res = compareScopedNames((*tdp)->fqname, tdd->fqname);

        if (res == 0 && strictParse)
        {
            fatalScopedName(tdd->fqname);
            fatal(" already defined\n");
        }

        if (res >= 0)
            break;
    }

    tdd->next = *tdp;
    *tdp = tdd;

    tdd->module->nrtypedefs++;
}


/*
 * Speculatively try and resolve any typedefs.  In some cases (eg. when
 * comparing template signatures) it helps to use the real type if it is known.
 * Note that this wouldn't be necessary if we required that all types be known
 * before they are used.
 */
static void resolveAnyTypedef(sipSpec *pt, argDef *ad)
{
    argDef orig = *ad;

    while (ad->atype == defined_type)
    {
        ad->atype = no_type;
        searchTypedefs(pt, ad->u.snd, ad);

        /*
         * Don't resolve to a template type as it may be superceded later on
         * by a more specific mapped type.
         */
        if (ad->atype == no_type || ad->atype == template_type)
        {
            *ad = orig;
            break;
        }
    }
}


/*
 * Return TRUE if the template signatures are the same.  A deep comparison is
 * used for mapped type templates where we want to recurse into any nested
 * templates.
 */
int sameTemplateSignature(signatureDef *tmpl_sd, signatureDef *args_sd,
        int deep)
{
    int a;

    if (tmpl_sd->nrArgs != args_sd->nrArgs)
        return FALSE;

    for (a = 0; a < tmpl_sd->nrArgs; ++a)
    {
        argDef *tmpl_ad = &tmpl_sd->args[a];
        argDef *args_ad = &args_sd->args[a];

        /*
         * If we are doing a shallow comparision (ie. for class templates) then
         * a type name in the template signature matches anything in the
         * argument signature.
         */
        if (tmpl_ad->atype == defined_type && !deep)
            continue;

        /*
         * For type names only compare the references and pointers, and do the
         * same for any nested templates.
         */
        if (tmpl_ad->atype == defined_type && args_ad->atype == defined_type)
        {
            if (isReference(tmpl_ad) != isReference(args_ad) || tmpl_ad->nrderefs != args_ad->nrderefs)
                return FALSE;
        }
        else if (tmpl_ad->atype == template_type && args_ad->atype == template_type)
        {
            if (!sameTemplateSignature(&tmpl_ad->u.td->types, &args_ad->u.td->types, deep))
                return FALSE;
        }
        else if (!sameBaseType(tmpl_ad, args_ad))
            return FALSE;
    }

    return TRUE;
}


/*
 * Create a new variable.
 */
static void newVar(sipSpec *pt, moduleDef *mod, char *name, int isstatic,
        argDef *type, optFlags *of, codeBlock *acode, codeBlock *gcode,
        codeBlock *scode, int section)
{
    varDef *var;
    classDef *escope = currentScope();
    nameDef *nd;

    /*
     * For the moment we don't support capsule variables because it needs the
     * API major version increasing.
     */
    if (type->atype == capsule_type)
        yyerror("Capsule variables not yet supported");

    /* Check the section. */
    if (section != 0)
    {
        if ((section & SECT_IS_PUBLIC) == 0)
            yyerror("Class variables must be in the public section");

        if (!isstatic && acode != NULL)
            yyerror("%AccessCode cannot be specified for non-static class variables");
    }

    if (isstatic && pt->genc)
        yyerror("Cannot have static members in a C structure");

    if (gcode != NULL || scode != NULL)
    {
        if (acode != NULL)
            yyerror("Cannot mix %AccessCode and %GetCode or %SetCode");

        if (escope == NULL)
            yyerror("Cannot specify %GetCode or %SetCode for global variables");
    }

    applyTypeFlags(mod, type, of);

    nd = cacheName(pt, getPythonName(mod, of, name));

    if (inMainModule())
        setIsUsedName(nd);

    checkAttributes(pt, mod, escope, NULL, nd->text, FALSE);

    var = sipMalloc(sizeof (varDef));

    var->pyname = nd;
    var->fqcname = text2scopedName((escope != NULL ? escope->iff : NULL),
            name);
    var->ecd = escope;
    var->module = mod;
    var->varflags = 0;
    var->no_typehint = getNoTypeHint(of);
    var->platforms = currentPlatforms;
    var->type = *type;
    appendCodeBlock(&var->accessfunc, acode);
    appendCodeBlock(&var->getcode, gcode);
    appendCodeBlock(&var->setcode, scode);

    if (isstatic || (escope != NULL && escope->iff->type == namespace_iface))
        setIsStaticVar(var);

    if (getOptFlag(of, "NoSetter", bool_flag) != NULL)
        setNoSetter(var);

    addVariable(pt, var);
}


/*
 * Create a new ctor.
 */
static void newCtor(moduleDef *mod, char *name, int sectFlags,
        signatureDef *args, optFlags *optflgs, codeBlock *methodcode,
        throwArgs *exceptions, signatureDef *cppsig, int explicit,
        docstringDef *docstring, codeBlock *premethodcode)
{
    ctorDef *ct, **ctp;
    classDef *cd = currentScope();

    /* Check the name of the constructor. */
    if (strcmp(classBaseName(cd), name) != 0)
        yyerror("Constructor doesn't have the same name as its class");

    /* Add to the list of constructors. */
    ct = sipMalloc(sizeof (ctorDef));

    if (sectFlags & SECT_IS_PROT && makeProtPublic)
    {
        sectFlags &= ~SECT_IS_PROT;
        sectFlags |= SECT_IS_PUBLIC;
    }

    /* Allow the signature to be used like an function signature. */
    memset(&args->result, 0, sizeof (argDef));
    args->result.atype = void_type;

    ct->docstring = docstring;
    ct->ctorflags = sectFlags;
    ct->no_typehint = getNoTypeHint(optflgs);
    ct->api_range = getAPIRange(optflgs);
    ct->pysig = *args;
    ct->cppsig = (cppsig != NULL ? cppsig : &ct->pysig);
    ct->exceptions = exceptions;
    ct->platforms = currentPlatforms;
    appendCodeBlock(&ct->methodcode, methodcode);
    appendCodeBlock(&ct->premethodcode, premethodcode);

    if (!isPrivateCtor(ct))
        setCanCreate(cd);

    if (isProtectedCtor(ct))
        setNeedsShadow(cd);

    if (explicit)
        setIsExplicitCtor(ct);

    getHooks(optflgs, &ct->prehook, &ct->posthook);

    if (getReleaseGIL(optflgs))
        setIsReleaseGILCtor(ct);
    else if (getHoldGIL(optflgs))
        setIsHoldGILCtor(ct);

    if (getTransfer(optflgs))
        setIsResultTransferredCtor(ct);

    if (getDeprecated(optflgs))
        setIsDeprecatedCtor(ct);

    if (!isPrivateCtor(ct))
        ct->kwargs = keywordArgs(mod, optflgs, &ct->pysig, FALSE);

    if (methodcode == NULL && getOptFlag(optflgs, "NoRaisesPyException", bool_flag) == NULL)
    {
        if (allRaisePyException(mod) || getOptFlag(optflgs, "RaisesPyException", bool_flag) != NULL)
            setRaisesPyExceptionCtor(ct);
    }

    if (getOptFlag(optflgs, "NoDerived", bool_flag) != NULL)
    {
        if (cppsig != NULL)
            yyerror("The /NoDerived/ annotation cannot be used with a C++ signature");

        if (methodcode == NULL)
            yyerror("The /NoDerived/ annotation must be used with %MethodCode");

        ct->cppsig = NULL;
    }

    if (getOptFlag(optflgs, "Default", bool_flag) != NULL)
    {
        if (cd->defctor != NULL)
            yyerror("A constructor with the /Default/ annotation has already been defined");

        cd->defctor = ct;
    }

    /* Append to the list. */
    for (ctp = &cd->ctors; *ctp != NULL; ctp = &(*ctp)->next)
        ;

    *ctp = ct;
}


/*
 * Create a new function.
 */
static void newFunction(sipSpec *pt, moduleDef *mod, classDef *c_scope,
        ifaceFileDef *ns_scope, mappedTypeDef *mt_scope, int sflags,
        int isstatic, int issignal, int isslot, int isvirt, char *name,
        signatureDef *sig, int isconst, int isabstract, optFlags *optflgs,
        codeBlock *methodcode, codeBlock *vcode, codeBlock *virtcallcode,
        throwArgs *exceptions, signatureDef *cppsig, docstringDef *docstring,
        int isfinal, codeBlock *premethodcode)
{
    static const char *annos[] = {
        "__len__",
        "__imatmul__",
        "__matmul__",
        "AbortOnException",
        "AllowNone",
        "API",
        "AutoGen",
        "Deprecated",
        "DisallowNone",
        "DocType",
        "Encoding",
        "Factory",
        "HoldGIL",
        "KeywordArgs",
        "KeepReference",
        "NewThread",
        "NoArgParser",
        "NoCopy",
        "NoRaisesPyException",
        "NoTypeHint",
        "NoVirtualErrorHandler",
        "Numeric",
        "PostHook",
        "PreHook",
        "PyInt",
        "PyName",
        "PyQtSignalHack",
        "RaisesPyException",
        "ReleaseGIL",
        "Sequence",
        "VirtualErrorHandler",
        "Transfer",
        "TransferBack",
        "TransferThis",
        "TypeHint",
        NULL
    };

    const char *pyname, *virt_error_handler;
    int factory, xferback, no_arg_parser, no_virt_error_handler;
    overDef *od, **odp, **headp;
    optFlag *of;

    checkAnnos(optflgs, annos);

    /* Extra checks for a C module. */
    if (pt->genc)
    {
        if (c_scope != NULL)
            yyerror("Function declaration not allowed in a struct in a C module");

        if (isstatic)
            yyerror("Static functions not allowed in a C module");

        if (exceptions != NULL)
            yyerror("Exceptions not allowed in a C module");

        /* Handle C void prototypes. */
        if (sig->nrArgs == 1)
        {
            argDef *vad = &sig->args[0];

            if (vad->atype == void_type && vad->nrderefs == 0)
                sig->nrArgs = 0;
        }
    }

    if (mt_scope != NULL)
        headp = &mt_scope->overs;
    else if (c_scope != NULL)
        headp = &c_scope->overs;
    else
        headp = &mod->overs;

    /*
     * See if the function has a non-lazy method.  These are methods that
     * Python expects to see defined in the type before any instance of the
     * type is created.
     */
    if (c_scope != NULL)
    {
        static const char *lazy[] = {
            "__getattribute__",
            "__getattr__",
            "__enter__",
            "__exit__",
            "__aenter__",
            "__aexit__",
            NULL
        };

        const char **l;

        for (l = lazy; *l != NULL; ++l)
            if (strcmp(name, *l) == 0)
            {
                setHasNonlazyMethod(c_scope);
                break;
            }
    }

    /* See if it is a factory method. */
    if (getOptFlag(optflgs, "Factory", bool_flag) != NULL)
        factory = TRUE;
    else
    {
        int a;

        factory = FALSE;

        /* Check /TransferThis/ wasn't specified. */
        if (c_scope == NULL || isstatic)
            for (a = 0; a < sig->nrArgs; ++a)
                if (isThisTransferred(&sig->args[a]))
                    yyerror("/TransferThis/ may only be specified in constructors and class methods");
    }

    /* See if the result is to be returned to Python ownership. */
    xferback = (getOptFlag(optflgs, "TransferBack", bool_flag) != NULL);

    if (factory && xferback)
        yyerror("/TransferBack/ and /Factory/ cannot both be specified");

    /* Create a new overload definition. */

    od = sipMalloc(sizeof (overDef));

    getSourceLocation(&od->sloc);

    /* Set the overload flags. */

    if ((sflags & SECT_IS_PROT) && makeProtPublic)
    {
        sflags &= ~SECT_IS_PROT;
        sflags |= SECT_IS_PUBLIC | OVER_REALLY_PROT;
    }

    od->overflags = sflags;

    if (issignal)
    {
        resetIsSlot(od);
        setIsSignal(od);
    }
    else if (isslot)
    {
        resetIsSignal(od);
        setIsSlot(od);
    }

    od->no_typehint = getNoTypeHint(optflgs);

    if (isSignal(od))
        if ((of = getOptFlag(optflgs, "PyQtSignalHack", integer_flag)) != NULL)
            od->pyqt_signal_hack = of->fvalue.ival;

    if (factory)
        setIsFactory(od);

    if (xferback)
        setIsResultTransferredBack(od);

    if (getTransfer(optflgs))
        setIsResultTransferred(od);

    if (getOptFlag(optflgs, "TransferThis", bool_flag) != NULL)
        setIsThisTransferredMeth(od);

    if (methodcode == NULL && getOptFlag(optflgs, "NoRaisesPyException", bool_flag) == NULL)
    {
        if (allRaisePyException(mod) || getOptFlag(optflgs, "RaisesPyException", bool_flag) != NULL)
            setRaisesPyException(od);
    }

    if (isProtected(od))
        setNeedsShadow(c_scope);

    if ((isSlot(od) || isSignal(od)) && !isPrivate(od))
    {
        if (isSignal(od))
            setNeedsShadow(c_scope);

        pt->sigslots = TRUE;
    }

    if (isSignal(od) && (methodcode != NULL || vcode != NULL || virtcallcode != NULL))
        yyerror("Cannot provide code for signals");

    if (isstatic)
    {
        if (isSignal(od))
            yyerror("Static functions cannot be signals");

        if (isvirt)
            yyerror("Static functions cannot be virtual");

        setIsStatic(od);
    }

    if (isconst)
        setIsConst(od);

    if (isfinal)
        setIsFinal(od);

    if (isabstract)
    {
        if (sflags == 0)
            yyerror("Non-class function specified as abstract");

        setIsAbstract(od);
    }

    if ((of = getOptFlag(optflgs, "AutoGen", opt_name_flag)) != NULL)
    {
        if (of->fvalue.sval == NULL || isEnabledFeature(of->fvalue.sval))
            setIsAutoGen(od);
    }

    virt_error_handler = getVirtErrorHandler(optflgs);
    no_virt_error_handler = (getOptFlag(optflgs, "NoVirtualErrorHandler", bool_flag) != NULL);

    if (isvirt)
    {
        if (!isfinal)
        {
            setIsVirtual(od);
            setNeedsShadow(c_scope);
        }

        if (getOptFlag(optflgs, "AbortOnException", bool_flag) != NULL)
            setAbortOnException(od);

        if (no_virt_error_handler)
        {
            if (virt_error_handler != NULL)
                yyerror("/VirtualErrorHandler/ and /NoVirtualErrorHandler/ provided");

            setNoErrorHandler(od);
        }
        else
        {
            od->virt_error_handler = virt_error_handler;
        }
    }
    else
    {
        if (vcode != NULL)
            yyerror("%VirtualCatcherCode provided for non-virtual function");

        if (virt_error_handler != NULL)
            yyerror("/VirtualErrorHandler/ provided for non-virtual function");

        if (no_virt_error_handler)
            yyerror("/NoVirtualErrorHandler/ provided for non-virtual function");
    }

    od->cppname = name;
    od->pysig = *sig;
    od->cppsig = (cppsig != NULL ? cppsig : &od->pysig);
    od->exceptions = exceptions;
    od->platforms = currentPlatforms;
    appendCodeBlock(&od->methodcode, methodcode);
    appendCodeBlock(&od->premethodcode, premethodcode);
    appendCodeBlock(&od->virtcallcode, virtcallcode);
    appendCodeBlock(&od->virtcode, vcode);

    no_arg_parser = (getOptFlag(optflgs, "NoArgParser", bool_flag) != NULL);

    if (no_arg_parser)
    {
        if (methodcode == NULL)
            yyerror("%MethodCode must be supplied if /NoArgParser/ is specified");
    }
    else
    {
        /*
         * The argument parser requires that there is nothing after an
         * ellipsis.
         */
        checkEllipsis(sig);
    }

    if (cppsig != NULL)
        checkEllipsis(cppsig);

    if (getOptFlag(optflgs, "NoCopy", bool_flag) != NULL)
        setNoCopy(&od->pysig.result);

    if (getAllowNone(optflgs))
        setAllowNone(&od->pysig.result);

    if (getDisallowNone(optflgs))
        setDisallowNone(&od->pysig.result);

    handleKeepReference(optflgs, &od->pysig.result, mod);

    pyname = getPythonName(mod, optflgs, name);

    od->common = findFunction(pt, mod, c_scope, ns_scope, mt_scope, pyname,
            (methodcode != NULL), sig->nrArgs, no_arg_parser);

    if (isProtected(od))
        setHasProtected(od->common);

    if (strcmp(pyname, "__delattr__") == 0)
        setIsDelattr(od);

    od->docstring = docstring;

    od->api_range = getAPIRange(optflgs);

    if (od->api_range == NULL)
        setNotVersioned(od->common);

    if (getOptFlag(optflgs, "Numeric", bool_flag) != NULL)
    {
        if (isSequence(od->common))
            yyerror("/Sequence/ has already been specified");

        setIsNumeric(od->common);
    }

    if (getOptFlag(optflgs, "Sequence", bool_flag) != NULL)
    {
        if (isNumeric(od->common))
            yyerror("/Numeric/ has already been specified");

        setIsSequence(od->common);
    }

    /* Methods that run in new threads must be virtual. */
    if (getOptFlag(optflgs, "NewThread", bool_flag) != NULL)
    {
        argDef *res;

        if (!isvirt)
            yyerror("/NewThread/ may only be specified for virtual functions");

        /*
         * This is an arbitary limitation to make the code generator slightly
         * easier - laziness on my part.
         */
        res = &od->cppsig->result;

        if (res->atype != void_type || res->nrderefs != 0)
            yyerror("/NewThread/ may only be specified for void functions");

        setIsNewThread(od);
    }

    getHooks(optflgs, &od->prehook, &od->posthook);

    if (getReleaseGIL(optflgs))
        setIsReleaseGIL(od);
    else if (getHoldGIL(optflgs))
        setIsHoldGIL(od);

    if (getDeprecated(optflgs))
        setIsDeprecated(od);

    if (!isPrivate(od) && !isSignal(od) && (od->common->slot == no_slot || od->common->slot == call_slot))
    {
        od->kwargs = keywordArgs(mod, optflgs, &od->pysig, hasProtected(od->common));

        if (od->kwargs != NoKwArgs)
            setUseKeywordArgs(od->common);

        /*
         * If the overload is protected and defined in an imported module then
         * we need to make sure that any other overloads' keyword argument
         * names are marked as used.
         */
        if (isProtected(od) && !inMainModule())
        {
            overDef *kwod;

            for (kwod = c_scope->overs; kwod != NULL; kwod = kwod->next)
                if (kwod->common == od->common && kwod->kwargs != NoKwArgs)
                {
                    int a;

                    for (a = 0; a < kwod->pysig.nrArgs; ++a)
                    {
                        argDef *ad = &kwod->pysig.args[a];

                        if (kwod->kwargs == OptionalKwArgs && ad->defval == NULL)
                            continue;

                        if (ad->name != NULL)
                            setIsUsedName(ad->name);
                    }
                }
        }
    }

    od->next = NULL;

    /* See if we want to auto-generate some methods. */
    if (getOptFlag(optflgs, "__len__", bool_flag) != NULL)
    {
        overDef *len;

        len = sipMalloc(sizeof (overDef));

        len->cppname = "__len__";
        len->overflags = SECT_IS_PUBLIC;
        len->pysig.result.atype = ssize_type;
        len->pysig.nrArgs = 0;
        len->cppsig = &len->pysig;

        if ((len->methodcode = od->methodcode) == NULL)
        {
            char *buf = sipStrdup("            sipRes = (SIP_SSIZE_T)sipCpp->");
            codeBlock *code;

            append(&buf, od->cppname);
            append(&buf, "();\n");

            code = sipMalloc(sizeof (codeBlock));

            code->frag = buf;
            code->filename = "Auto-generated";
            code->linenr = 1;

            appendCodeBlock(&len->methodcode, code);
        }

        len->common = findFunction(pt, mod, c_scope, ns_scope, mt_scope,
                len->cppname, TRUE, 0, FALSE);

        len->platforms = od->platforms;
        len->next = od->next;
        od->next = len;
    }

    if (getOptFlag(optflgs, "__matmul__", bool_flag) != NULL)
    {
        overDef *matmul;

        matmul = sipMalloc(sizeof (overDef));

        matmul->cppname = "__matmul__";
        matmul->overflags = SECT_IS_PUBLIC;
        matmul->pysig = od->pysig;
        matmul->cppsig = (cppsig != NULL ? cppsig : &matmul->pysig);

        matmul->methodcode = od->methodcode;

        matmul->common = findFunction(pt, mod, c_scope, ns_scope, mt_scope,
                matmul->cppname, (matmul->methodcode != NULL),
                matmul->pysig.nrArgs, FALSE);

        matmul->platforms = od->platforms;
        matmul->next = od->next;
        od->next = matmul;
    }

    if (getOptFlag(optflgs, "__imatmul__", bool_flag) != NULL)
    {
        overDef *imatmul;

        imatmul = sipMalloc(sizeof (overDef));

        imatmul->cppname = "__imatmul__";
        imatmul->overflags = SECT_IS_PUBLIC;
        imatmul->pysig = od->pysig;
        imatmul->cppsig = (cppsig != NULL ? cppsig : &imatmul->pysig);

        imatmul->methodcode = od->methodcode;

        imatmul->common = findFunction(pt, mod, c_scope, ns_scope, mt_scope,
                imatmul->cppname, (imatmul->methodcode != NULL),
                imatmul->pysig.nrArgs, FALSE);

        imatmul->platforms = od->platforms;
        imatmul->next = od->next;
        od->next = imatmul;
    }

    /* Append to the list. */
    for (odp = headp; *odp != NULL; odp = &(*odp)->next)
        ;

    *odp = od;
}


/*
 * Return the Python name based on the C/C++ name and any /PyName/ annotation.
 */
static const char *getPythonName(moduleDef *mod, optFlags *optflgs,
        const char *cname)
{
    const char *pname;
    optFlag *of;
    autoPyNameDef *apnd;

    /* Use the explicit name if given. */
    if ((of = getOptFlag(optflgs, "PyName", name_flag)) != NULL)
        return of->fvalue.sval;

    /* Apply any automatic naming rules. */
    pname = cname;

    for (apnd = mod->autopyname; apnd != NULL; apnd = apnd->next)
    {
        size_t len = strlen(apnd->remove_leading);

        if (strncmp(pname, apnd->remove_leading, len) == 0)
            pname += len;
    }

    return pname;
}


/*
 * Cache a name in a module.  Entries in the cache are stored in order of
 * decreasing length.
 */
nameDef *cacheName(sipSpec *pt, const char *name)
{
    nameDef *nd, **ndp;
    size_t len;

    /* Allow callers to be lazy about checking if there is really a name. */
    if (name == NULL)
        return NULL;

    /* Skip entries that are too large. */
    ndp = &pt->namecache;
    len = strlen(name);

    while (*ndp != NULL && (*ndp)->len > len)
        ndp = &(*ndp)->next;

    /* Check entries that are the right length. */
    for (nd = *ndp; nd != NULL && nd->len == len; nd = nd->next)
        if (memcmp(nd->text, name, len) == 0)
            return nd;

    /* Create a new one. */
    nd = sipMalloc(sizeof (nameDef));

    nd->nameflags = 0;
    nd->text = name;
    nd->len = len;
    nd->next = *ndp;

    *ndp = nd;

    return nd;
}


/*
 * Find (or create) an overloaded function name.
 */
static memberDef *findFunction(sipSpec *pt, moduleDef *mod, classDef *c_scope,
        ifaceFileDef *ns_scope, mappedTypeDef *mt_scope, const char *pname,
        int hwcode, int nrargs, int no_arg_parser)
{
    static struct slot_map {
        const char *name;   /* The slot name. */
        slotType type;      /* The corresponding type. */
        int needs_hwcode;   /* Set if handwritten code is required. */
        int nrargs;         /* Nr. of arguments. */
    } slot_table[] = {
        {"__str__", str_slot, TRUE, 0},
        {"__int__", int_slot, FALSE, 0},
        {"__long__", long_slot, FALSE, 0},
        {"__float__", float_slot, FALSE, 0},
        {"__len__", len_slot, TRUE, 0},
        {"__contains__", contains_slot, TRUE, 1},
        {"__add__", add_slot, FALSE, 1},
        {"__sub__", sub_slot, FALSE, 1},
        {"__mul__", mul_slot, FALSE, 1},
        {"__div__", div_slot, FALSE, 1},
        {"__mod__", mod_slot, FALSE, 1},
        {"__floordiv__", floordiv_slot, TRUE, 1},
        {"__truediv__", truediv_slot, FALSE, 1},
        {"__and__", and_slot, FALSE, 1},
        {"__or__", or_slot, FALSE, 1},
        {"__xor__", xor_slot, FALSE, 1},
        {"__lshift__", lshift_slot, FALSE, 1},
        {"__rshift__", rshift_slot, FALSE, 1},
        {"__iadd__", iadd_slot, FALSE, 1},
        {"__isub__", isub_slot, FALSE, 1},
        {"__imul__", imul_slot, FALSE, 1},
        {"__idiv__", idiv_slot, FALSE, 1},
        {"__imod__", imod_slot, FALSE, 1},
        {"__ifloordiv__", ifloordiv_slot, TRUE, 1},
        {"__itruediv__", itruediv_slot, FALSE, 1},
        {"__iand__", iand_slot, FALSE, 1},
        {"__ior__", ior_slot, FALSE, 1},
        {"__ixor__", ixor_slot, FALSE, 1},
        {"__ilshift__", ilshift_slot, FALSE, 1},
        {"__irshift__", irshift_slot, FALSE, 1},
        {"__invert__", invert_slot, FALSE, 0},
        {"__call__", call_slot, FALSE, -1},
        {"__getitem__", getitem_slot, FALSE, 1},
        {"__setitem__", setitem_slot, TRUE, 2},
        {"__delitem__", delitem_slot, TRUE, 1},
        {"__lt__", lt_slot, FALSE, 1},
        {"__le__", le_slot, FALSE, 1},
        {"__eq__", eq_slot, FALSE, 1},
        {"__ne__", ne_slot, FALSE, 1},
        {"__gt__", gt_slot, FALSE, 1},
        {"__ge__", ge_slot, FALSE, 1},
        {"__cmp__", cmp_slot, FALSE, 1},
        {"__bool__", bool_slot, TRUE, 0},
        {"__nonzero__", bool_slot, TRUE, 0},
        {"__neg__", neg_slot, FALSE, 0},
        {"__pos__", pos_slot, FALSE, 0},
        {"__abs__", abs_slot, TRUE, 0},
        {"__repr__", repr_slot, TRUE, 0},
        {"__hash__", hash_slot, TRUE, 0},
        {"__index__", index_slot, TRUE, 0},
        {"__iter__", iter_slot, TRUE, 0},
        {"__next__", next_slot, TRUE, 0},
        {"__setattr__", setattr_slot, TRUE, 2},
        {"__delattr__", delattr_slot, TRUE, 1},
        {"__matmul__", matmul_slot, FALSE, 1},
        {"__imatmul__", imatmul_slot, FALSE, 1},
        {"__await__", await_slot, TRUE, 0},
        {"__aiter__", aiter_slot, TRUE, 0},
        {"__anext__", anext_slot, TRUE, 0},
        {NULL, no_slot, FALSE, 0}
    };

    memberDef *md, **flist;
    struct slot_map *sm;
    slotType st;

    /* Get the slot type. */
    st = no_slot;

    for (sm = slot_table; sm->name != NULL; ++sm)
        if (strcmp(sm->name, pname) == 0)
        {
            if (sm->needs_hwcode && !hwcode)
                yyerror("This Python slot requires %MethodCode");

            if (sm->nrargs >= 0)
            {
                if (mt_scope == NULL && c_scope == NULL)
                {
                    /* Global operators need one extra argument. */
                    if (sm -> nrargs + 1 != nrargs)
                        yyerror("Incorrect number of arguments to global operator");
                }
                else if (sm->nrargs != nrargs)
                    yyerror("Incorrect number of arguments to Python slot");
            }

            st = sm->type;

            break;
        }

    /* Check there is no name clash. */
    checkAttributes(pt, mod, c_scope, mt_scope, pname, TRUE);

    /* See if it already exists. */
    if (mt_scope != NULL)
        flist = &mt_scope->members;
    else if (c_scope != NULL)
        flist = &c_scope->members;
    else
        flist = &mod->othfuncs;

    /* __delattr__ is implemented as __setattr__. */
    if (st == delattr_slot)
    {
        if (inMainModule())
            setIsUsedName(cacheName(pt, pname));

        st = setattr_slot;
        pname = "__setattr__";
    }

    for (md = *flist; md != NULL; md = md->next)
        if (strcmp(md->pyname->text, pname) == 0 && md->module == mod)
            break;

    if (md == NULL)
    {
        /* Create a new one. */
        md = sipMalloc(sizeof (memberDef));

        md->pyname = cacheName(pt, pname);
        md->memberflags = 0;
        md->slot = st;
        md->module = mod;
        md->ns_scope = ns_scope;
        md->next = *flist;

        *flist = md;

        if (inMainModule())
            setIsUsedName(md->pyname);

        if (no_arg_parser)
            setNoArgParser(md);
    }
    else if (noArgParser(md))
        yyerror("Another overload has already been defined that is annotated as /NoArgParser/");

    /* Global operators are a subset. */
    if (mt_scope == NULL && c_scope == NULL && st != no_slot && st != neg_slot && st != pos_slot && !isNumberSlot(md) && !isInplaceNumberSlot(md) && !isRichCompareSlot(md))
        yyerror("Global operators must be either numeric or comparison operators");

    return md;
}


/*
 * Search a set of flags for a particular one.
 */
static optFlag *findOptFlag(optFlags *flgs, const char *name)
{
    int f;

    for (f = 0; f < flgs->nrFlags; ++f)
    {
        optFlag *of = &flgs->flags[f];

        if (strcmp(of->fname, name) == 0)
            return of;
    }

    return NULL;
}


/*
 * Search a set of flags for a particular one and check its type.
 */
static optFlag *getOptFlag(optFlags *flgs, const char *name, flagType ft)
{
    optFlag *of = findOptFlag(flgs, name);

    if (of != NULL)
    {
        /* An optional name can look like a boolean or a name. */
        if (ft == opt_name_flag)
        {
            if (of->ftype == bool_flag)
            {
                of->ftype = opt_name_flag;
                of->fvalue.sval = NULL;
            }
            else if (of->ftype == name_flag)
            {
                of->ftype = opt_name_flag;
            }
        }

        /* An optional integer can look like a boolean or an integer. */
        if (ft == opt_integer_flag)
        {
            if (of->ftype == bool_flag)
            {
                of->ftype = opt_integer_flag;
                of->fvalue.ival = -1;
            }
            else if (of->ftype == integer_flag)
            {
                of->ftype = opt_integer_flag;
            }
        }

        if (ft != of->ftype)
            yyerror("Annotation has a value of the wrong type");
    }

    return of;
}


/*
 * A name is going to be used as a Python attribute name within a Python scope
 * (ie. a Python dictionary), so check against what we already know is going in
 * the same scope in case there is a clash.
 */
static void checkAttributes(sipSpec *pt, moduleDef *mod, classDef *py_c_scope,
        mappedTypeDef *py_mt_scope, const char *attr, int isfunc)
{
    enumDef *ed;
    varDef *vd;
    classDef *cd;

    /* We don't do any check for a non-strict parse. */
    if (!strictParse)
        return;

    /* Check the enums. */
    for (ed = pt->enums; ed != NULL; ed = ed->next)
    {
        if (ed->pyname == NULL)
            continue;

        if (py_c_scope != NULL)
        {
            if (ed->ecd != py_c_scope)
                continue;
        }
        else if (py_mt_scope != NULL)
        {
            if (ed->emtd != py_mt_scope)
                continue;
        }
        else if (ed->ecd != NULL || ed->emtd != NULL)
        {
            continue;
        }

        if (strcmp(ed->pyname->text, attr) == 0)
            yyerror("There is already an enum in scope with the same Python name");

        if (!isScopedEnum(ed))
        {
            enumMemberDef *emd;

            for (emd = ed->members; emd != NULL; emd = emd->next)
                if (strcmp(emd->pyname->text, attr) == 0)
                    yyerror("There is already an enum member in scope with the same Python name");
        }
    }

    /*
     * Only check the members if this attribute isn't a member because we can
     * handle members with the same name in the same scope.
     */
    if (!isfunc)
    {
        memberDef *md, *membs;
        overDef *overs;

        if (py_mt_scope != NULL)
        {
            membs = py_mt_scope->members;
            overs = py_mt_scope->overs;
        }
        else if (py_c_scope != NULL)
        {
            membs = py_c_scope->members;
            overs = py_c_scope->overs;
        }
        else
        {
            membs = mod->othfuncs;
            overs = mod->overs;
        }

        for (md = membs; md != NULL; md = md->next)
        {
            overDef *od;

            if (strcmp(md->pyname->text, attr) != 0)
                continue;

            /* Check for a conflict with all overloads. */
            for (od = overs; od != NULL; od = od->next)
            {
                if (od->common != md)
                    continue;

                yyerror("There is already a function in scope with the same Python name");
            }
        }
    }

    /* If the scope was a mapped type then that's all we have to check. */
    if (py_mt_scope != NULL)
        return;

    /* Check the variables. */
    for (vd = pt->vars; vd != NULL; vd = vd->next)
    {
        if (vd->ecd != py_c_scope)
            continue;

        if (strcmp(vd->pyname->text,attr) == 0)
            yyerror("There is already a variable in scope with the same Python name");
    }

    /* Check the classes. */
    for (cd = pt->classes; cd != NULL; cd = cd->next)
    {
        if (cd->ecd != py_c_scope || cd->pyname == NULL)
            continue;

        if (strcmp(cd->pyname->text, attr) == 0 && !isExternal(cd))
            yyerror("There is already a class or namespace in scope with the same Python name");
    }

    /* Check the exceptions. */
    if (py_c_scope == NULL)
    {
        exceptionDef *xd;

        for (xd = pt->exceptions; xd != NULL; xd = xd->next)
            if (xd->pyname != NULL && strcmp(xd->pyname, attr) == 0)
                yyerror("There is already an exception with the same Python name");
    }

    /* Check the properties. */
    if (py_c_scope != NULL)
    {
        propertyDef *pd;

        for (pd = py_c_scope->properties; pd != NULL; pd = pd->next)
            if (strcmp(pd->name->text, attr) == 0)
                yyerror("There is already a property with the same name");
    }
}


/*
 * Append a code block to a list of them.
 */
static void appendCodeBlock(codeBlockList **headp, codeBlock *cb)
{
    codeBlockList *cbl;

    /* Handle the trivial case. */
    if (cb == NULL)
        return;

    /* Find the end of the list. */
    while (*headp != NULL)
    {
        /* Ignore if the block is already in the list. */
        if ((*headp)->block == cb)
            return;

        headp = &(*headp)->next;
    }

    cbl = sipMalloc(sizeof (codeBlockList));
    cbl->block = cb;

    *headp = cbl;
}


/*
 * Append a code block list to an existing list.
 */
void appendCodeBlockList(codeBlockList **headp, codeBlockList *cbl)
{
    while (cbl != NULL)
    {
        appendCodeBlock(headp, cbl->block);
        cbl = cbl->next;
    }
}


/*
 * Handle the end of a fully parsed a file.
 */
static void handleEOF()
{
    /*
     * Check that the number of nested if's is the same as when we started
     * the file.
     */

    if (stackPtr > currentContext.ifdepth)
        fatal("Too many %%If statements in %s\n", previousFile);

    if (stackPtr < currentContext.ifdepth)
        fatal("Too many %%End statements in %s\n", previousFile);
}


/*
 * Handle the end of a fully parsed a module.
 */
static void handleEOM()
{
    moduleDef *from;

    /* Check it has been named. */
    if (currentModule->name == NULL)
        fatal("No %%Module has been specified for module defined in %s\n",
                previousFile);

    from = currentContext.prevmod;

    if (from != NULL)
    {
        if (from->encoding == no_type)
            from->encoding = currentModule->encoding;

        if (isCallSuperInitUndefined(from))
        {
            if (isCallSuperInitYes(currentModule))
                setCallSuperInitYes(from);
            else
                setCallSuperInitNo(from);
        }
    }

    /* The previous module is now current. */
    currentModule = from;
}


/*
 * Find an existing qualifier.
 */
static qualDef *findQualifier(const char *name)
{
    moduleDef *mod;

    for (mod = currentSpec->modules; mod != NULL; mod = mod->next)
    {
        qualDef *qd;

        for (qd = mod->qualifiers; qd != NULL; qd = qd->next)
            if (strcmp(qd->name, name) == 0)
                return qd;
    }

    /* Qualifiers corresponding to the SIP version are created on the fly. */
    if (name[0] == 'S' && name[1] == 'I' && name[2] == 'P' && name[3] == '_')
    {
        const char *cp = &name[3];
        int major, minor, patch;

        cp = getInt(cp, &major);
        cp = getInt(cp, &minor);
        cp = getInt(cp, &patch);

        if (*cp != '\0')
            yyerror("Unexpected character after SIP version number");

        return allocQualifier(currentModule, -1,
                (major << 16) | (minor << 8) | patch, TRUE, name,
                time_qualifier);
    }

    return NULL;
}


/*
 * Get an integer from string.
 */
static const char *getInt(const char *cp, int *ip)
{
    /* Handle the default value. */
    *ip = 0;

    if (*cp == '\0')
        return cp;

    /* There must be a leading underscore. */
    if (*cp++ != '_')
        yyerror("An underscore must separate the parts of a SIP version number");

    while (isdigit(*cp))
    {
        *ip *= 10;
        *ip += *cp - '0';
        ++cp;
    }

    return cp;
}


/*
 * Find an existing API.
 */
apiVersionRangeDef *findAPI(sipSpec *pt, const char *name)
{
    moduleDef *mod;

    for (mod = pt->modules; mod != NULL; mod = mod->next)
    {
        apiVersionRangeDef *avd;

        for (avd = mod->api_versions; avd != NULL; avd = avd->next)
            if (strcmp(avd->api_name->text, name) == 0)
                return avd;
    }

    return NULL;
}


/*
 * Return a copy of a scoped name.
 */
scopedNameDef *copyScopedName(scopedNameDef *snd)
{
    scopedNameDef *head;

    head = NULL;

    while (snd != NULL)
    {
        appendScopedName(&head,text2scopePart(snd -> name));
        snd = snd -> next;
    }

    return head;
}


/*
 * Append a name to a list of scopes.
 */
void appendScopedName(scopedNameDef **headp,scopedNameDef *newsnd)
{
    while (*headp != NULL)
        headp = &(*headp) -> next;

    *headp = newsnd;
}


/*
 * Free a scoped name - but not the text itself.
 */
void freeScopedName(scopedNameDef *snd)
{
    while (snd != NULL)
    {
        scopedNameDef *next = snd -> next;

        free(snd);

        snd = next;
    }
}


/*
 * Convert a text string to a scope part structure.
 */
static scopedNameDef *text2scopePart(char *text)
{
    scopedNameDef *snd;

    snd = sipMalloc(sizeof (scopedNameDef));

    snd->name = text;
    snd->next = NULL;

    return snd;
}


/*
 * Convert a text string to a fully scoped name.
 */
static scopedNameDef *text2scopedName(ifaceFileDef *scope, char *text)
{
    return scopeScopedName(scope, text2scopePart(text));
}


/*
 * Prepend any current scope to a scoped name.
 */
static scopedNameDef *scopeScopedName(ifaceFileDef *scope, scopedNameDef *name)
{
    scopedNameDef *snd;

    snd = (scope != NULL ? copyScopedName(scope->fqcname) : text2scopePart(""));

    appendScopedName(&snd, name);

    return snd;
}


/*
 * Return a pointer to the tail part of a scoped name.
 */
char *scopedNameTail(scopedNameDef *snd)
{
    if (snd == NULL)
        return NULL;

    while (snd->next != NULL)
        snd = snd->next;

    return snd->name;
}


/*
 * Push the given scope onto the scope stack.
 */
static void pushScope(classDef *scope)
{
    if (currentScopeIdx >= MAX_NESTED_SCOPE)
        fatal("Internal error: increase the value of MAX_NESTED_SCOPE\n");

    scopeStack[currentScopeIdx] = scope;
    sectFlagsStack[currentScopeIdx] = sectionFlags;

    ++currentScopeIdx;
}


/*
 * Pop the scope stack.
 */
static void popScope(void)
{
    if (currentScopeIdx > 0)
        sectionFlags = sectFlagsStack[--currentScopeIdx];
}


/*
 * Return non-zero if the current input should be parsed rather than be
 * skipped.
 */
static int notSkipping()
{
    return (stackPtr == 0 ? TRUE : skipStack[stackPtr - 1]);
}


/*
 * Return the value of an expression involving a time period.
 */
static int timePeriod(const char *lname, const char *uname)
{
    int line;
    qualDef *qd, *lower, *upper;
    moduleDef *mod;

    if (lname == NULL)
        lower = NULL;
    else if ((lower = findQualifier(lname)) == NULL || lower->qtype != time_qualifier)
        yyerror("Lower bound is not a time version");

    if (uname == NULL)
        upper = NULL;
    else if ((upper = findQualifier(uname)) == NULL || upper->qtype != time_qualifier)
        yyerror("Upper bound is not a time version");

    /* Sanity checks on the bounds. */
    if (lower == NULL && upper == NULL)
        yyerror("Lower and upper bounds cannot both be omitted");

    if (lower != NULL && upper != NULL)
    {
        if (lower->module != upper->module || lower->line != upper->line)
            yyerror("Lower and upper bounds are from different timelines");

        if (lower == upper)
            yyerror("Lower and upper bounds must be different");

        if (lower->order > upper->order)
            yyerror("Later version specified as lower bound");
    }

    /* Go through each slot in the relevant timeline. */
    if (lower != NULL)
    {
        mod = lower->module;
        line = lower->line;
    }
    else
    {
        mod = upper->module;
        line = upper->line;
    }

    /* Handle the SIP version number pseudo-timeline. */
    if (line < 0)
    {
        if (lower != NULL && SIP_VERSION < lower->order)
            return FALSE;

        if (upper != NULL && SIP_VERSION >= upper->order)
            return FALSE;

        return TRUE;
    }

    for (qd = mod->qualifiers; qd != NULL; qd = qd->next)
    {
        if (qd->qtype != time_qualifier || qd->line != line)
            continue;

        if (selectedQualifier(neededQualifiers, qd))
        {
            if (lower != NULL && qd->order < lower->order)
                return FALSE;

            if (upper != NULL && qd->order >= upper->order)
                return FALSE;

            return TRUE;
        }
    }

    /*
     * If there is no upper bound then assume the expression is true unless
     * the lower bound is a backstop.
     */
    if (upper == NULL)
        return !isBackstop(lower);

    /*
     * If the upper limit corresponds to a backstop then assume the expression
     * is true.
     */
    return isBackstop(upper);
}


/*
 * See if a qualifier is a backstop.
 */
static int isBackstop(qualDef *qd)
{
    stringList *sl;

    for (sl = backstops; sl != NULL; sl = sl->next)
        if (strcmp(qd->name, sl->s) == 0)
            return TRUE;

    return FALSE;
}


/*
 * Return the value of an expression involving a single platform or feature.
 */
static int platOrFeature(char *name, int optnot)
{
    int this;
    qualDef *qd;

    if ((qd = findQualifier(name)) == NULL || qd->qtype == time_qualifier)
        yyerror("No such platform or feature");

    /* Assume this sub-expression is false. */

    this = FALSE;

    if (qd->qtype == feature_qualifier)
    {
        if (!excludedFeature(excludedQualifiers, qd))
            this = TRUE;
    }
    else
    {
        if (!strictParse)
        {
            if (optnot)
            {
                moduleDef *mod;

                /* Add every platform except the one we have. */
                for (mod = currentSpec->modules; mod != NULL; mod = mod->next)
                {
                    qualDef *not_qd;

                    for (not_qd = mod->qualifiers; not_qd != NULL; not_qd = not_qd->next)
                        if (not_qd->qtype == platform_qualifier && strcmp(not_qd->name, qd->name) != 0)
                            addPlatform(not_qd);
                }
            }
            else
            {
                addPlatform(qd);
            }

            /*
             * If it is a non-strict parse then this is always TRUE, ie. we
             * never skip because of the platform.
             */
            return TRUE;
        }

        if (selectedQualifier(neededQualifiers, qd))
            this = TRUE;
    }

    if (optnot)
        this = !this;

    return this;
}


/*
 * Add a platform to the current list of platforms if it is not already there.
 */
static void addPlatform(qualDef *qd)
{
    platformDef *pd;

    for (pd = currentPlatforms; pd != NULL; pd = pd->next)
        if (pd->qualifier == qd)
            return;

    pd = sipMalloc(sizeof (platformDef));
    pd->qualifier = qd;
    pd->next = currentPlatforms;
    currentPlatforms = pd;
}


/*
 * Return TRUE if the given qualifier is excluded.
 */
int excludedFeature(stringList *xsl, qualDef *qd)
{
    while (xsl != NULL)
    {
        if (strcmp(qd->name, xsl->s) == 0)
            return TRUE;

        xsl = xsl->next;
    }

    return !qd->default_enabled;
}


/*
 * Return TRUE if the given qualifier is needed.
 */
int selectedQualifier(stringList *needed_qualifiers, qualDef *qd)
{
    stringList *sl;

    for (sl = needed_qualifiers; sl != NULL; sl = sl->next)
        if (strcmp(qd->name, sl->s) == 0)
            return qd->default_enabled;

    return FALSE;
}


/*
 * Return the current scope.  currentScope() is only valid if notSkipping()
 * returns non-zero.
 */
static classDef *currentScope(void)
{
    return (currentScopeIdx > 0 ? scopeStack[currentScopeIdx - 1] : NULL);
}


/*
 * Create a new qualifier.
 */
static void newQualifier(moduleDef *mod, int line, int order,
        int default_enabled, const char *name, qualType qt)
{
    /* Check it doesn't already exist. */
    if (findQualifier(name) != NULL)
        yyerror("Version is already defined");

    allocQualifier(mod, line, order, default_enabled, name, qt);
}


/*
 * Allocate a new qualifier.
 */
static qualDef *allocQualifier(moduleDef *mod, int line, int order,
        int default_enabled, const char *name, qualType qt)
{
    qualDef *qd;

    qd = sipMalloc(sizeof (qualDef));

    qd->name = name;
    qd->qtype = qt;
    qd->module = mod;
    qd->line = line;
    qd->order = order;
    qd->default_enabled = default_enabled;
    qd->next = mod->qualifiers;

    mod->qualifiers = qd;

    return qd;
}


/*
 * Create a new imported module.
 */
static void newImport(const char *filename)
{
    moduleDef *from, *mod;
    moduleListDef *mld;

    /* Create a new module if it has not already been defined. */
    for (mod = currentSpec->modules; mod != NULL; mod = mod->next)
        if (strcmp(mod->file, filename) == 0)
            break;

    from = currentModule;

    if (mod == NULL)
    {
        newModule(NULL, filename);
        mod = currentModule;
    }
    else if (from->encoding == no_type)
    {
        /* Import any defaults from the already parsed module. */
        from->encoding = mod->encoding;
    }

    /* Add the new import unless it has already been imported. */
    for (mld = from->imports; mld != NULL; mld = mld->next)
        if (mld->module == mod)
            return;

    mld = sipMalloc(sizeof (moduleListDef));
    mld->module = mod;
    mld->next = from->imports;

    from->imports = mld;
}


/*
 * Set up pointers to hook names.
 */
static void getHooks(optFlags *optflgs,char **pre,char **post)
{
    optFlag *of;

    if ((of = getOptFlag(optflgs,"PreHook",name_flag)) != NULL)
        *pre = of -> fvalue.sval;
    else
        *pre = NULL;

    if ((of = getOptFlag(optflgs,"PostHook",name_flag)) != NULL)
        *post = of -> fvalue.sval;
    else
        *post = NULL;
}


/*
 * Get the /Transfer/ option flag.
 */
static int getTransfer(optFlags *optflgs)
{
    return (getOptFlag(optflgs, "Transfer", bool_flag) != NULL);
}


/*
 * Get the /ReleaseGIL/ option flag.
 */
static int getReleaseGIL(optFlags *optflgs)
{
    return (getOptFlag(optflgs, "ReleaseGIL", bool_flag) != NULL);
}


/*
 * Get the /HoldGIL/ option flag.
 */
static int getHoldGIL(optFlags *optflgs)
{
    return (getOptFlag(optflgs, "HoldGIL", bool_flag) != NULL);
}


/*
 * Get the /Deprecated/ option flag.
 */
static int getDeprecated(optFlags *optflgs)
{
    return (getOptFlag(optflgs, "Deprecated", bool_flag) != NULL);
}


/*
 * Get the /AllowNone/ option flag.
 */
static int getAllowNone(optFlags *optflgs)
{
    return (getOptFlag(optflgs, "AllowNone", bool_flag) != NULL);
}


/*
 * Get the /DisallowNone/ option flag.
 */
static int getDisallowNone(optFlags *optflgs)
{
    return (getOptFlag(optflgs, "DisallowNone", bool_flag) != NULL);
}


/*
 * Get the /VirtualErrorHandler/ option flag.
 */
static const char *getVirtErrorHandler(optFlags *optflgs)
{
    optFlag *of = getOptFlag(optflgs, "VirtualErrorHandler", name_flag);

    if (of == NULL)
        return NULL;

    return of->fvalue.sval;
}


/*
 * Get the /DocType/ option flag.
 */
static const char *getDocType(optFlags *optflgs)
{
    optFlag *of = getOptFlag(optflgs, "DocType", string_flag);

    if (of == NULL)
        return NULL;

    deprecated("/DocType/ is deprecated\n");

    return of->fvalue.sval;
}


/*
 * Get the /TypeHintValue/ option flag.
 */
static const char *getTypeHintValue(optFlags *optflgs)
{
    optFlag *of = getOptFlag(optflgs, "TypeHintValue", string_flag);

    if (of != NULL)
        return of->fvalue.sval;

    if ((of = getOptFlag(optflgs, "DocValue", string_flag)) != NULL)
    {
        deprecated("/DocValue/ is deprecated\n");

        return of->fvalue.sval;
    }

    return NULL;
}


/*
 * Get the /TypeHint/, /TypeHintIn/ and /TypeHintOut/ option flags.
 */
static void getTypeHints(optFlags *optflgs, typeHintDef **in,
        typeHintDef **out)
{
    optFlag *of;
    typeHintDef *thd;

    if ((of = getOptFlag(optflgs, "TypeHint", string_flag)) != NULL)
        thd = newTypeHint(of->fvalue.sval);
    else
        thd = NULL;

    if ((of = getOptFlag(optflgs, "TypeHintIn", string_flag)) != NULL)
    {
        if (thd != NULL)
            yywarning("/TypeHintIn/ overrides /TypeHint/");

        *in = newTypeHint(of->fvalue.sval);
    }
    else
    {
        *in = thd;
    }

    if ((of = getOptFlag(optflgs, "TypeHintOut", string_flag)) != NULL)
    {
        if (thd != NULL)
            yywarning("/TypeHintOut/ overrides /TypeHint/");

        *out = newTypeHint(of->fvalue.sval);
    }
    else
    {
        *out = thd;
    }
}


/*
 * Get the /NoTypeHint/ option flag.
 */
static int getNoTypeHint(optFlags *optflgs)
{
    return (getOptFlag(optflgs, "NoTypeHint", bool_flag) != NULL);
}


/*
 * Return TRUE if the PyQt4 plugin was specified.
 */
int pluginPyQt4(sipSpec *pt)
{
    return stringFind(pt->plugins, "PyQt4");
}


/*
 * Return TRUE if the PyQt5 plugin was specified.
 */
int pluginPyQt5(sipSpec *pt)
{
    return stringFind(pt->plugins, "PyQt5");
}


/*
 * Return TRUE if a list of strings contains a given entry.
 */
static int stringFind(stringList *sl, const char *s)
{
    while (sl != NULL)
    {
        if (strcmp(sl->s, s) == 0)
            return TRUE;

        sl = sl->next;
    }

    return FALSE;
}


/*
 * Set the name of a module.
 */
static void setModuleName(sipSpec *pt, moduleDef *mod, const char *fullname)
{
    mod->fullname = cacheName(pt, fullname);

    if (inMainModule())
        setIsUsedName(mod->fullname);

    if ((mod->name = strrchr(fullname, '.')) != NULL)
        mod->name++;
    else
        mod->name = fullname;
}


/*
 * Define a new class and set its name.
 */
static void defineClass(scopedNameDef *snd, classList *supers, optFlags *of)
{
    classDef *cd;
    typeHintDef *in, *out;

    getTypeHints(of, &in, &out);

    cd = newClass(currentSpec, class_iface, getAPIRange(of),
            fullyQualifiedName(snd), getVirtErrorHandler(of), in, out,
            getTypeHintValue(of));
    cd->supers = supers;

    pushScope(cd);
}


/*
 * Return a fully qualified scoped name.
 */
static scopedNameDef *fullyQualifiedName(scopedNameDef *snd)
{
    classDef *scope = currentScope();

    return scopeScopedName((scope != NULL ? scope->iff : NULL), snd);
}


/*
 * Complete the definition of a class.
 */
static classDef *completeClass(scopedNameDef *snd, optFlags *of, int has_def)
{
    classDef *cd = currentScope();

    /* See if the class was defined or just declared. */
    if (has_def)
    {
        if (snd->next != NULL)
            yyerror("A scoped name cannot be given in a class/struct definition");

    }
    else if (cd->supers != NULL)
        yyerror("Class/struct has super-classes but no definition");
    else
        setIsOpaque(cd);

    finishClass(currentSpec, currentModule, cd, of);
    popScope();

    /*
     * Check that external classes have only been declared at the global scope.
     */
    if (isExternal(cd) && currentScope() != NULL)
        yyerror("External classes/structs can only be declared in the global scope");

    return cd;
}


/*
 * Add a variable to the list so that the list remains sorted.
 */
static void addVariable(sipSpec *pt, varDef *vd)
{
    varDef **at = &pt->vars;

    while (*at != NULL)
    {
        if (strcmp(vd->pyname->text, (*at)->pyname->text) < 0)
            break;

        at = &(*at)->next;
    }

    vd->next = *at;
    *at = vd;
}


/*
 * Update a type according to optional flags.
 */
static void applyTypeFlags(moduleDef *mod, argDef *ad, optFlags *flags)
{
    ad->doctype = getDocType(flags);
    getTypeHints(flags, &ad->typehint_in, &ad->typehint_out);

    if (getOptFlag(flags, "PyInt", bool_flag) != NULL)
    {
        if (ad->atype == string_type)
            ad->atype = byte_type;
        else if (ad->atype == sstring_type)
            ad->atype = sbyte_type;
        else if (ad->atype == ustring_type)
            ad->atype = ubyte_type;
    }

    if (ad->atype == string_type && !isArray(ad) && !isReference(ad))
    {
        optFlag *of;

        if ((of = getOptFlag(flags, "Encoding", string_flag)) == NULL)
        {
            if (mod->encoding != no_type)
                ad->atype = mod->encoding;
            else
                ad->atype = string_type;
        }
        else if ((ad->atype = convertEncoding(of->fvalue.sval)) == no_type)
            yyerror("The value of the /Encoding/ annotation must be one of \"ASCII\", \"Latin-1\", \"UTF-8\" or \"None\"");
    }
}


/*
 * Return the keyword argument support converted from a string.
 */
static KwArgs convertKwArgs(const char *kwargs)
{
    if (strcmp(kwargs, "None") == 0)
        return NoKwArgs;

    if (strcmp(kwargs, "All") == 0)
        return AllKwArgs;

    if (strcmp(kwargs, "Optional") == 0)
        return OptionalKwArgs;

    yyerror("The style of keyword argument support must be one of \"All\", \"Optional\" or \"None\"");
}


/*
 * Return the Format for a string.
 */
static Format convertFormat(const char *format)
{
    if (strcmp(format, "raw") == 0)
        return raw;

    if (strcmp(format, "deindented") == 0)
        return deindented;

    yyerror("The docstring format must be either \"raw\" or \"deindented\"");
}


/*
 * Return the Signature for a string.
 */
static Signature convertSignature(const char *signature)
{
    if (strcmp(signature, "discarded") == 0)
        return discarded;

    if (strcmp(signature, "prepended") == 0)
        return prepended;

    if (strcmp(signature, "appended") == 0)
        return appended;

    yyerror("The docstring signature must be either \"discarded\", \"prepended\" or \"appended\"");
}


/*
 * Return the argument type for a string with the given encoding or no_type if
 * the encoding was invalid.
 */
static argType convertEncoding(const char *encoding)
{
    if (strcmp(encoding, "ASCII") == 0)
        return ascii_string_type;

    if (strcmp(encoding, "Latin-1") == 0)
        return latin1_string_type;

    if (strcmp(encoding, "UTF-8") == 0)
        return utf8_string_type;

    if (strcmp(encoding, "None") == 0)
        return string_type;

    return no_type;
}


/*
 * Get the /API/ option flag.
 */
static apiVersionRangeDef *getAPIRange(optFlags *optflgs)
{
    optFlag *of;

    if ((of = getOptFlag(optflgs, "API", api_range_flag)) == NULL)
        return NULL;

    return of->fvalue.aval;
}


/*
 * Return the API range structure and version number corresponding to the
 * given API range.
 */
static apiVersionRangeDef *convertAPIRange(moduleDef *mod, nameDef *name,
        int from, int to)
{
    int index;
    apiVersionRangeDef *avd, **avdp;

    /* Handle the trivial case. */
    if (from == 0 && to == 0)
        return NULL;

    for (index = 0, avdp = &mod->api_ranges; (*avdp) != NULL; avdp = &(*avdp)->next, ++index)
    {
        avd = *avdp;

        if (avd->api_name == name && avd->from == from && avd->to == to)
            return avd;
    }

    /* The new one must be appended so that version numbers remain valid. */
    avd = sipMalloc(sizeof (apiVersionRangeDef));

    avd->api_name = name;
    avd->from = from;
    avd->to = to;
    avd->index = index;

    avd->next = NULL;
    *avdp = avd;

    return avd;
}


/*
 * Return the style of keyword argument support for a signature.
 */
static KwArgs keywordArgs(moduleDef *mod, optFlags *optflgs, signatureDef *sd,
        int need_name)
{
    KwArgs kwargs;
    optFlag *ka_anno, *no_ka_anno;

    /* Get the default. */
    kwargs = mod->kwargs;

    /*
     * Get the possible annotations allowing /KeywordArgs/ to have different
     * types of values.
     */
    ka_anno = findOptFlag(optflgs, "KeywordArgs");
    no_ka_anno = getOptFlag(optflgs, "NoKeywordArgs", bool_flag);

    if (no_ka_anno != NULL)
    {
        if (ka_anno != NULL)
            yyerror("/KeywordArgs/ and /NoKeywordArgs/ cannot both be specified");

        deprecated("/NoKeywordArgs/ is deprecated, use /KeywordArgs=\"None\" instead");

        kwargs = NoKwArgs;
    }
    else if (ka_anno != NULL)
    {
        /* A string value is the non-deprecated type. */
        if (ka_anno->ftype == string_flag)
        {
            kwargs = convertKwArgs(ka_anno->fvalue.sval);
        }
        else
        {
            deprecated("/KeywordArgs/ is deprecated, use /KeywordArgs=\"All\" instead");

            /* Get it again to check the type. */
            ka_anno = getOptFlag(optflgs, "KeywordArgs", bool_flag);
        }
    }

    /* An ellipsis cannot be used with keyword arguments. */
    if (sd->nrArgs > 0 && sd->args[sd->nrArgs - 1].atype == ellipsis_type)
        kwargs = NoKwArgs;

    if (kwargs != NoKwArgs)
    {
        int a, is_name = FALSE;

        /*
         * Mark argument names as being used and check there is at least one.
         */
        for (a = 0; a < sd->nrArgs; ++a)
        {
            argDef *ad = &sd->args[a];

            if (kwargs == OptionalKwArgs && ad->defval == NULL)
                continue;

            if (ad->name != NULL)
            {
                if (need_name || inMainModule())
                    setIsUsedName(ad->name);

                is_name = TRUE;
            }
        }

        if (!is_name)
            kwargs = NoKwArgs;
    }

    return kwargs;
}


/*
 * Extract the version of a string value optionally associated with a
 * particular feature.
 */
static char *convertFeaturedString(char *fs)
{
    while (fs != NULL)
    {
        char *next, *value;

        /* Individual values are ';' separated. */
        if ((next = strchr(fs, ';')) != NULL)
            *next++ = '\0';

        /* Features and values are ':' separated. */
        if ((value = strchr(fs, ':')) == NULL)
        {
            /* This is an unconditional value so just return it. */
            return strip(fs);
        }

        *value++ = '\0';

        if (isEnabledFeature(strip(fs)))
            return strip(value);

        fs = next;
    }

    /* No value was enabled. */
    return NULL;
}


/*
 * Return the stripped version of a string.
 */
static char *strip(char *s)
{
    while (*s == ' ')
        ++s;

    if (*s != '\0')
    {
        char *cp = &s[strlen(s) - 1];

        while (*cp == ' ')
            *cp-- = '\0';
    }

    return s;
}


/*
 * Return TRUE if the given feature is enabled.
 */
static int isEnabledFeature(const char *name)
{
    qualDef *qd;

    if ((qd = findQualifier(name)) == NULL || qd->qtype != feature_qualifier)
        yyerror("No such feature");

    return !excludedFeature(excludedQualifiers, qd);
}


/*
 * Add a property definition to a class.
 */
static void addProperty(sipSpec *pt, moduleDef *mod, classDef *cd,
        const char *name, const char *get, const char *set,
        docstringDef *docstring)
{
    propertyDef *pd;

    checkAttributes(pt, mod, cd, NULL, name, FALSE);

    pd = sipMalloc(sizeof (propertyDef));

    pd->name = cacheName(pt, name);
    pd->get = get;
    pd->set = set;
    pd->docstring = docstring;
    pd->platforms = currentPlatforms;
    pd->next = cd->properties;

    cd->properties = pd;

    if (inMainModule())
        setIsUsedName(pd->name);
}


/*
 * Configure a module and return the (possibly new) current module.
 */
static moduleDef *configureModule(sipSpec *pt, moduleDef *module,
        const char *filename, const char *name, int c_module, KwArgs kwargs,
        int use_arg_names, int use_limited_api, int call_super_init,
        int all_raise_py_exc, const char *def_error_handler,
        docstringDef *docstring)
{
    moduleDef *mod;

    /* Check the module hasn't already been defined. */
    for (mod = pt->modules; mod != NULL; mod = mod->next)
        if (mod->fullname != NULL && strcmp(mod->fullname->text, name) == 0)
            yyerror("Module is already defined");

    /*
     * If we are in a container module then create a component module and make
     * it current.
     */
    if (isContainer(module) || module->container != NULL)
    {
        mod = allocModule();

        mod->file = filename;
        mod->container = (isContainer(module) ? module : module->container);

        module = mod;
    }

    setModuleName(pt, module, name);
    module->kwargs = kwargs;
    module->virt_error_handler = def_error_handler;
    module->docstring = docstring;

    if (all_raise_py_exc)
        setAllRaisePyException(module);

    if (use_arg_names)
        setUseArgNames(module);

    if (use_limited_api)
        setUseLimitedAPI(module);

    if (call_super_init == 0)
        setCallSuperInitNo(module);
    else if (call_super_init > 0)
        setCallSuperInitYes(module);

    if (pt->genc < 0)
        pt->genc = c_module;
    else if (pt->genc != c_module)
        yyerror("Cannot mix C and C++ modules");

    return module;
}


/*
 * Add a Python naming rule to a module.
 */
static void addAutoPyName(moduleDef *mod, const char *remove_leading)
{
    autoPyNameDef *apnd, **apndp;

    for (apndp = &mod->autopyname; *apndp != NULL; apndp = &(*apndp)->next)
        ;

    apnd = sipMalloc(sizeof (autoPyNameDef));
    apnd->remove_leading = remove_leading;
    apnd->next = *apndp;

    *apndp = apnd;
}


/*
 * Check that no invalid or unknown annotations are given.
 */
static void checkAnnos(optFlags *annos, const char *valid[])
{
    if (parsingCSignature && annos->nrFlags != 0)
    {
        deprecated("Annotations should not be used in explicit C/C++ signatures");
    }
    else
    {
        int i;

        for (i = 0; i < annos->nrFlags; i++)
        {
            const char **name;

            for (name = valid; *name != NULL; ++name)
                if (strcmp(*name, annos->flags[i].fname) == 0)
                    break;

            if (*name == NULL)
                yywarning("Annotation is unknown");
        }
    }
}


/*
 * Check that no annotations were given.
 */
static void checkNoAnnos(optFlags *annos, const char *msg)
{
    if (annos->nrFlags != 0)
        deprecated(msg);
}


/*
 * Handle any /KeepReference/ annotation for a type.
 */
static void handleKeepReference(optFlags *optflgs, argDef *ad, moduleDef *mod)
{
    optFlag *of;

    if ((of = getOptFlag(optflgs, "KeepReference", opt_integer_flag)) != NULL)
    {
        setKeepReference(ad);

        if ((ad->key = of->fvalue.ival) < -1)
            yyerror("/KeepReference/ key cannot be negative");

        /* If there was no explicit key then auto-allocate one. */
        if (ad->key == -1)
            ad->key = mod->next_key--;
    }
}


/*
 * Configure the mapped type annotations that are also valid with mapped type
 * templates.
 */
static void mappedTypeAnnos(mappedTypeDef *mtd, optFlags *optflgs)
{
    if (getOptFlag(optflgs, "NoRelease", bool_flag) != NULL)
        setNoRelease(mtd);

    if (getAllowNone(optflgs))
        setHandlesNone(mtd);

    mtd->doctype = getDocType(optflgs);
    getTypeHints(optflgs, &mtd->typehint_in, &mtd->typehint_out);
    mtd->typehint_value = getTypeHintValue(optflgs);
}


/*
 * Initialise an argument with the derefences of another, plus a new one.
 */
static void add_new_deref(argDef *new, argDef *orig, int isconst)
{
    if ((new->nrderefs = orig->nrderefs + 1) >= MAX_NR_DEREFS)
        yyerror("Internal error - increase the value of MAX_NR_DEREFS");

    memcpy(&new->derefs[0], &orig->derefs[0], sizeof (new->derefs));
    new->derefs[orig->nrderefs] = isconst;
}


/*
 * Add the dereferences from one type to another.
 */
static void add_derefs(argDef *dst, argDef *src)
{
    int i;

    for (i = 0; i < src->nrderefs; ++i)
    {
        if (dst->nrderefs >= MAX_NR_DEREFS - 1)
            fatal("Internal error - increase the value of MAX_NR_DEREFS\n");

        dst->derefs[dst->nrderefs++] = src->derefs[i];
    }
}


/*
 * Check if a word is a Python keyword (or has been at any time).
 */
int isPyKeyword(const char *word)
{
    static const char *kwds[] = {
        "False", "None", "True", "and", "as", "assert", "break", "class",
        "continue", "def", "del", "elif", "else", "except", "finally", "for",
        "from", "global", "if", "import", "in", "is", "lambda", "nonlocal",
        "not", "or", "pass", "raise", "return", "try", "while", "with'"
        "yield",
        /* Historical keywords. */
        "exec", "print",
        NULL
    };

    const char **kwd;

    for (kwd = kwds; *kwd != NULL; ++kwd)
        if (strcmp(*kwd, word) == 0)
            return TRUE;

    return FALSE;
}


/*
 * Check there is nothing after an ellipsis.
 */
static void checkEllipsis(signatureDef *sd)
{
    int a;

    for (a = 0; a < sd->nrArgs; ++a)
        if (sd->args[a].atype == ellipsis_type && a < sd->nrArgs - 1)
            yyerror("An ellipsis must be at the end of the argument list if /NoArgParser/ is not specified");
}
