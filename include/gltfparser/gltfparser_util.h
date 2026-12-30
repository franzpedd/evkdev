#ifndef GLTFPARSER_UTIL_INCLUDED
#define GLTFPARSER_UTIL_INCLUDED

#include "gltfparser_defines.h"
#include "gltfparser_types.h"

/* HEADER_ONLY_ASSEMBLER_START */

#ifdef __cplusplus
extern "C" {
#endif

/// @brief reads a whole file into a heap buffer. USE "gltf_fileread" INSTEAD
GLTFPARSER_API glTF2Result gltf_fileread_impl(const char* path, unsigned long long* inoutSize, void** outData, const char* file, int line);

/// @brief memcmp-compatible comparison (unsigned long long based)
GLTFPARSER_API int gltf_memory_cmp(const void* s1, const void* s2, unsigned long long n);

/// @brief strncpy-compatible copy that guarantees null-termination when size >= 1
GLTFPARSER_API void* gltf_strncpy_impl(void* dest, const char* src, unsigned long long size);

/// @brief strncmp-compatible comparison
GLTFPARSER_API int gltf_strncmp_impl(const char* s1, const char* s2, unsigned long long n);

/// @brief strchr-compatible search
GLTFPARSER_API char* gltf_strchr_impl(const char* str, int c);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/// @brief macro so that __FILE__/__LINE__ report the caller's location
#define gltf_fileread(path, size, data) gltf_fileread_impl((path), (size), (data), __FILE__, __LINE__)

#ifdef __cplusplus
}
#endif

/* HEADER_ONLY_ASSEMBLER_STOP */

#endif // GLTFPARSER_UTIL_INCLUDED