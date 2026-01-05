#pragma once

typedef unsigned int uint;
typedef unsigned long long ullong;
typedef unsigned char uchar;

#ifdef WIN64_

#elif defined(WIN32_)

#elif defined(_LINUX_)
#else

#endif

#ifdef KPI_EXPORTS
#define KPI __declspec(dllexport)
#else
#define KPI __declspec(dllimport)
#endif



