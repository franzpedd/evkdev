#ifndef TOOLBOX_DHASHTABLE_INCLUDED
#define TOOLBOX_DHASHTABLE_INCLUDED

#include "toolbox/toolbox_defines.h"
#include "toolbox/toolbox_types.h"

/* HEADER_ONLY_ASSEMBLER_START */

#ifdef __cplusplus
extern "C" {
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// functions
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/// @brief creates the hashtable
TOOLBOX_API dhashtable* dhashtable_init();

/// @brief creates the hashtable with custom memory allocation functions
TOOLBOX_API dhashtable* dhashtable_init_memfuncs(const toolbox_memfuncs* memfuncs);

/// @brief destroys the hashtable
TOOLBOX_API void dhashtable_destroy(dhashtable* table);

/// @brief inserts an item into the hashtable
TOOLBOX_API toolbox_result dhashtable_insert(dhashtable* table, const char* key, void* value);

/// @brief deletes an item from the hashtable
TOOLBOX_API toolbox_result dhashtable_delete(dhashtable* table, const char* key);

/// @brief returns a peek at the given hash entry associated with given key
TOOLBOX_API void* dhashtable_lookup(dhashtable* table, const char* key);

/// @brief checks if a given key exists in the hashtable
TOOLBOX_API bool dhashtable_contains(dhashtable* table, const char* key);

/// @brief returns how many entries exists in the hashtable
TOOLBOX_API unsigned long long dhashtable_count(dhashtable* table);

/// @brief clears all entries from the hashtable
TOOLBOX_API void dhashtable_clear(dhashtable* table);

/// @brief iterates over all entries (callback returns false to stop)
TOOLBOX_API void dhashtable_foreach(dhashtable* table, bool (*callback)(const char* key, void* value, void* userdata), void* userdata);

#ifdef __cplusplus
}
#endif

/* HEADER_ONLY_ASSEMBLER_STOP */

#endif // TOOLBOX_DHASHTABLE_INCLUDED