#ifndef ARES_INCLUDE_ARES_EXPORT_H
#define ARES_INCLUDE_ARES_EXPORT_H

#if defined(_WIN32) && defined(ARES_SHARED_LIBRARY)
#if define(ARES_BUILDEING_LIBRARY)
#define ARES_API __declspec(dllexport)
#else
#define ARES_API __declspec(dllimport)
#endif

#elif defined(__GNUC__) && defined(ARES_SHARED_LIBRARY)
#define ARES_API __attribute__((visibility("default")))
#else
#define ARES_API

#endif

#endif


