//-------------------------------------------------------------------------------------------
#ifndef __ALPHA_COMMONTYPES_H
#define __ALPHA_COMMONTYPES_H
//-------------------------------------------------------------------------------------------

#include <QtGlobal>

//-------------------------------------------------------------------------------------------
// ALPHA_WINDOWS - Windows platform
// ALPHA_POSIX   - Posix standard API
//-------------------------------------------------------------------------------------------

#if defined(Q_OS_WIN32)
#define ALPHA_WINDOWS
#elif defined(Q_OS_MAC)
#define ALPHA_POSIX
#define ALPHA_MACOSX
#elif defined(Q_OS_LINUX)
#define ALPHA_POSIX
#define ALPHA_LINUX
#endif

//-------------------------------------------------------------------------------------------

#if defined(ALPHA_WINDOWS)
#include <windows.h>
#elif defined(ALPHA_POSIX)
#include <pthread.h>
#endif

#include <math.h>
#include <stdlib.h>

#include <QString>

//-------------------------------------------------------------------------------------------
#if defined(Q_OS_WIN32)
//-------------------------------------------------------------------------------------------

typedef char tchar;
typedef char tbyte;
typedef char tint8;

typedef unsigned char tuchar;
typedef unsigned char tubyte;
typedef unsigned char tuint8;

typedef short tshort;
typedef short tint16;

typedef unsigned short tushort;
typedef unsigned short tuint16;

typedef int tint;
typedef int tint32;

typedef unsigned int tuint;
typedef unsigned int tuint32;

typedef float tfloat32;
typedef double tfloat64;

typedef __int64 tint64;
typedef unsigned __int64 tuint64;

typedef HANDLE t_thread;

const tchar c_Separator[] = "\\";
const tchar c_SeparatorChar = '\\';

//-------------------------------------------------------------------------------------------
#elif defined(Q_OS_MAC)
//-------------------------------------------------------------------------------------------

typedef char tchar;
typedef char tbyte;
typedef char tint8;

typedef unsigned char tuchar;
typedef unsigned char tubyte;
typedef unsigned char tuint8;

typedef short tshort;
typedef short tint16;

typedef unsigned short tushort;
typedef unsigned short tuint16;

typedef int tint;
typedef int tint32;

typedef unsigned int tuint;
typedef unsigned int tuint32;

typedef float tfloat32;
typedef double tfloat64;

typedef long long tint64;
typedef unsigned long long tuint64;

typedef pthread_t t_thread;

const tchar c_Separator[] = "/";
const tchar c_SeparatorChar = '/';

//-------------------------------------------------------------------------------------------
#elif defined(Q_OS_LINUX)
//-------------------------------------------------------------------------------------------

typedef char tchar;
typedef char tbyte;
typedef char tint8;

typedef unsigned char tuchar;
typedef unsigned char tubyte;
typedef unsigned char tuint8;

typedef short tshort;
typedef short tint16;

typedef unsigned short tushort;
typedef unsigned short tuint16;

typedef int tint;
typedef int tint32;

typedef unsigned int tuint;
typedef unsigned int tuint32;

typedef float tfloat32;
typedef double tfloat64;

typedef long long tint64;
typedef unsigned long long tuint64;

typedef pthread_t t_thread;

const tchar c_Separator[] = "/";
const tchar c_SeparatorChar = '/';

//-------------------------------------------------------------------------------------------
#endif
//-------------------------------------------------------------------------------------------

const tfloat32 c_PIf = 3.141592653589793238464264338832795f;
const tfloat64 c_PId = 3.141592653589793238464264338832795;

const tfloat32 c_sqrtTwo_f = 1.414213562373095f;
const tfloat64 c_sqrtTwo_d = 1.414213562373095;

const tfloat32 c_sqrtThree_f = 1.7320508075688772935274463415059f;
const tfloat64 c_sqrtThree_d = 1.7320508075688772935274463415059;

//-------------------------------------------------------------------------------------------
#endif
//-------------------------------------------------------------------------------------------
