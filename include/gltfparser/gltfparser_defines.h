#ifndef GLTFPARSER_DEFINES_INCLUDED
#define GLTFPARSER_DEFINES_INCLUDED

/* HEADER_ONLY_ASSEMBLER_START */

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// defines the building configuration
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// build mode selection (only one should be defined)
// GLTFPARSER_HEADER_ONLY  - Header-only (all functions static inline)
// GLTFPARSER_SHARED       - Shared library (DLL/SO)
// GLTFPARSER_STATIC       - Static library (default)

#if defined(GLTFPARSER_SHARED)
    #if defined(_WIN32)
        #if defined(GLTFPARSER_EXPORT) 
            #define GLTFPARSER_API __declspec(dllexport)
        #else
            #define GLTFPARSER_API __declspec(dllimport)
        #endif
    #elif defined(__GNUC__) || defined(__clang__)
        #if defined(GLTFPARSER_EXPORT)
            #define GLTFPARSER_API __attribute__((visibility("default")))
        #else
            #define GLTFPARSER_API
        #endif
    #else
        #define GLTFPARSER_API
    #endif
#else
    #define GLTFPARSER_API
#endif

#if defined(GLTFPARSER_HEADER_ONLY)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
        #undef GLTFPARSER_API
        #define GLTFPARSER_API static inline
    #else
        #undef GLTFPARSER_API
        #define GLTFPARSER_API static  // fallback for C89
    #endif
#endif // GLTFPARSER_HEADER_ONLY

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// general macros
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/// @brief sets how many characters the loging system can hold
#ifndef GLTF_LOG_BUFFER_SIZE
    #define GLTF_LOG_BUFFER_SIZE 2048
#endif

/* HEADER_ONLY_ASSEMBLER_STOP */

#endif // GLTFPARSER_DEFINES_INCLUDED