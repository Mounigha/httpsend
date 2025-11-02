#pragma once

// Version information
#define HTTPSEND_VERSION_MAJOR 1
#define HTTPSEND_VERSION_MINOR 0
#define HTTPSEND_VERSION_PATCH 0
#define HTTPSEND_VERSION "1.0.0"

// Export macros
#if defined(HTTPSEND_STATIC)
  // Static library - no export/import needed
  #define HTTPSEND_API
#elif defined(_WIN32)
  #if defined(HTTPSEND_EXPORTS)
    #define HTTPSEND_API __declspec(dllexport)
  #else
    #define HTTPSEND_API __declspec(dllimport)
  #endif
#else
  #define HTTPSEND_API __attribute__((visibility("default")))
#endif
