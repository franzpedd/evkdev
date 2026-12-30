#include "gltfparser/gltfparser_util.h"
#include "memm/memm.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* HEADER_ONLY_ASSEMBLER_START */

#ifdef __cplusplus
extern "C" {
#endif

// 64bit file position helpers
#if defined(_MSC_VER)
    #include <io.h>
    #define GLTF_FSEEK64(f, off, whence) _fseeki64((f), (long long)(off), (whence))
    #define GLTF_FTELL64(f)              _ftelli64((f))
#else
    // POSIX with _FILE_OFFSET_BITS=64, or already 64-bit on 64-bit systems
    #define GLTF_FSEEK64(f, off, whence) fseeko((f), (off_t)(off), (whence))
    #define GLTF_FTELL64(f)              ftello((f))
#endif

GLTFPARSER_API glTF2Result gltf_fileread_impl(const char* path, unsigned long long* inoutSize, void** outData, const char* file, int line) {
    if (!path || !inoutSize || !outData) return GLTF2_ERR_INVALID_ARG;

    *outData = NULL; // do not touch outputs until we succeed

    FILE* fp = fopen(path, "rb");
    if (!fp) return GLTF2_ERR_FILE_NOT_FOUND;

    // determine file size
    unsigned long long fileSize = *inoutSize;
    if (fileSize == 0) {
        if (GLTF_FSEEK64(fp, 0, SEEK_END) != 0) {
            fclose(fp);
            return GLTF2_ERR_FILE_SEEK;
        }

        long long length = GLTF_FTELL64(fp);
        if (length < 0) {
            fclose(fp);
            return GLTF2_ERR_FILE_SEEK;
        }

        if (GLTF_FSEEK64(fp, 0, SEEK_SET) != 0) {
            fclose(fp);
            return GLTF2_ERR_FILE_SEEK;
        }

        // guard against files larger than unsigned long long can represent
        if ((unsigned long long)length > (unsigned long long)SIZE_MAX) {
            fclose(fp);
            return GLTF2_ERR_FILE_TOO_LARGE;
        }

        fileSize = (unsigned long long)length;
    }

    // empty file: succeed with NULL data (or a zero-size allocation, caller's choice)
    if (fileSize == 0) {
        fclose(fp);
        *inoutSize = 0;
        *outData   = NULL;
        return GLTF2_OK;
    }

    char* buffer = (char*)memm_malloc(fileSize, file, line);
    if (!buffer) {
        fclose(fp);
        return GLTF2_ERR_OUT_OF_MEMORY;
    }

    unsigned long long readSize = fread(buffer, 1, fileSize, fp);
    fclose(fp);

    if (readSize != fileSize) {
        memm_free(buffer, file, line);
        return GLTF2_ERR_SHORT_READ;
    }

    *inoutSize = fileSize;
    *outData   = buffer;
    return GLTF2_OK;
}

GLTFPARSER_API int gltf_memory_cmp(const void* s1, const void* s2, unsigned long long n) {
    const unsigned char* p1 = (const unsigned char*)s1;
    const unsigned char* p2 = (const unsigned char*)s2;

    while (n-- > 0) {
        if (*p1 != *p2) {
            return (int)(*p1) - (int)(*p2);
        }
        p1++;
        p2++;
    }
    return 0;
}

GLTFPARSER_API void* gltf_strncpy_impl(void* dest, const char* src, unsigned long long size) {
    char* d = (char*)dest;
    unsigned long long i = 0;

    if (size == 0) return dest;

    // copy up to size - 1 bytes, always leaving room for the terminator
    for (; i + 1 < size && src[i] != '\0'; i++) d[i] = src[i]; 

    // zero-fill the rest, including the final byte
    for (; i < size; i++) d[i] = '\0';

    return dest;
}

GLTFPARSER_API int gltf_strncmp_impl(const char* s1, const char* s2, unsigned long long n) {
    const unsigned char* p1 = (const unsigned char*)s1;
    const unsigned char* p2 = (const unsigned char*)s2;

    while (n-- > 0) {
        if (*p1 != *p2) return (int)(*p1) - (int)(*p2);
        if (*p1 == '\0') return 0;
        p1++;
        p2++;
    }
    return 0;
}

GLTFPARSER_API char* gltf_strchr_impl(const char* str, int c) {
    if (str == NULL) return NULL;

    const char needle = (char)c;
    while (*str != '\0') {
        if (*str == needle) return (char*)str;
        str++;
    }

    // match the null terminator if requested
    if (needle == '\0') return (char*)str;

    return NULL;
}

#ifdef __cplusplus
}
#endif

/* HEADER_ONLY_ASSEMBLER_STOP */