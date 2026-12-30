#ifndef GLTFPARSER_INCLUDED
#define GLTFPARSER_INCLUDED

#include "gltfparser_defines.h"
#include "gltfparser_types.h"

/* HEADER_ONLY_ASSEMBLER_START */

#ifdef __cplusplus
extern "C" {
#endif

/// @brief attempts to parse a gltf formatted file
GLTFPARSER_API glTF2Result gltf_parse(const char* path, GLTF2* model);

/// @brief release the resources used by a GLTF2 object
GLTFPARSER_API void gltf_free(GLTF2* data);

/// @brief get all errors that has happened since last parse has occured
GLTFPARSER_API const char* gltf_get_error();

/// @brief clear all errors that has happened since last parse has occured
GLTFPARSER_API void gltf_clear_errors();

/// @brief trys to read an accessor element, returns NULL if element i can't be read
GLTFPARSER_API const void* gltf_accessor_element(const GLTF_Accessor* acc, unsigned long long i);

#ifdef __cplusplus
}
#endif

/* HEADER_ONLY_ASSEMBLER_STOP */

#endif // GLTFPARSER_INCLUDED