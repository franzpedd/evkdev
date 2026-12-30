#ifndef GLTFPARSER_INCLUDED
#define GLTFPARSER_INCLUDED
#define GLTFPARSER_HEADER_ONLY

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


#ifdef __cplusplus
extern "C" {
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// general types
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/// @brief result codes for utility functions that can fail
typedef enum {
    GLTF2_OK = 0,
    GLTF2_ERR_INVALID_ARG,
    GLTF2_ERR_FILE_NOT_FOUND,
    GLTF2_ERR_FILE_SEEK,
    GLTF2_ERR_FILE_TOO_LARGE,
    GLTF2_ERR_OUT_OF_MEMORY,
    GLTF2_ERR_SHORT_READ,
    GLTF2_ERR_READ_FILE,
    GLTF2_ERR_INVALID_FILE_SIZE,
    GLTF2_ERR_INVALID_GLTF_HEADER,
    GLTF2_ERR_UNSUPPORTED_GLTF_VERSION,
    GLTF2_ERR_INVALID_JSON_TOKEN_TYPE,
    GLTF2_ERR_INVALID_JSON_TOKEN_KEY,
    GLTF2_ERR_INVALID_JSON_CHUNK,
    GLTF2_ERR_INVALID_BIN_CHUNK,
    GLTF2_ERR_JSON_PARSE_FAILED,
    GLTF2_ERR_BIN_ALLOC_FAILED
} glTF2Result;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GLTF 2.0 specification types
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#accessor-data-types
typedef enum {
    Type_Scalar,
    Type_Vec2,
    Type_Vec3,
    Type_Vec4,
    Type_Mat2,
    Type_Mat3,
    Type_Mat4
} GLTF_Type;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#accessor-data-types
typedef enum {
    ComponentType_Byte           = 5120,
    ComponentType_Unsigned_Byte  = 5121,
    ComponentType_Short          = 5122,
    ComponentType_Unsigned_Short = 5123,
    ComponentType_Unsigned_Int   = 5125,
    ComponentType_Float          = 5126
} GLTF_ComponentType;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#buffers-and-buffer-views
typedef enum {
    BufferViewType_Invalid  = 0,
    BufferViewType_Vertex   = 34962,
    BufferViewType_Indices  = 34963
} GLTF_BufferViewType;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#animations
typedef enum {
    AnimationPathType_Invalid,
    AnimationPathType_Translation,
    AnimationPathType_Rotation,
    AnimationPathType_Scale,
    AnimationPathType_Weights
} GLTF_AnimationPathType;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#appendix-c-interpolation
typedef enum {
    InterpolationType_Linear,
    InterpolationType_Step,
    InterpolationType_CubicSpline
} GLTF_InterpolationType;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_camera_type
typedef enum {
    CameraType_Perspective,
    CameraType_Orthographic
} GLTF_CameraType;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_filtering
typedef enum {
    FilterType_Undefined            = 0,
    FilterType_Nearest              = 9728,
    FilterType_Linear               = 9729,
    FilterType_NearestMipmapNearest = 9984,
    FilterType_LinearMipmapNearest  = 9985,
    FilterType_NearestMipmapLinear  = 9986,
    FilterType_LinearMipmapLinear   = 9987
} GLTF_FilterType;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_wrapping
typedef enum {
    WrapMode_ClampToEdge    = 33071,
    WrapMode_MirroredRepeat = 33648,
    WrapMode_Repeat         = 10497
} GLTF_WrapMode;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#alpha-coverage
typedef enum {
    AlphaMode_Opaque,
    AlphaMode_Mask,
    AlphaMode_Blend
} GLTF_AlphaMode;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_mesh_primitive_mode
typedef enum {
    PrimitiveType_Points            = 0,
    PrimitiveType_Lines             = 1,
    PrimitiveType_LineLoop          = 2,
    PrimitiveType_LineStrip         = 3,
    PrimitiveType_Triangles         = 4,
    PrimitiveType_TriangleStrip     = 5,
    PrimitiveType_TriangleFan       = 6
} GLTF_PrimitiveType;

/// @brief GLTf 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_mesh_primitive_attributes
typedef enum {
    AttributeType_Invalid,
    AttributeType_Position,
    AttributeType_Normal,
    AttributeType_Tangent,
    AttributeType_TexCoord,
    AttributeType_Color,
    AttributeType_Joints,
    AttributeType_Weights,
    AttributeType_Custom
} GLTF_AttributeType;

/// @brief type of file loaded
typedef enum { 
    GLTF_FileType_GLB = 0,
    GLTF_FileType_GLTF,
} GLTF_FileType;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GLTF 2.0 specification structs
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/// @brief forward declaration
typedef struct GLTF_Node GLTF_Node;

/// @brief information about a extension
typedef struct {
    char* name;
    char* data;
    unsigned long long jsonLen;
} GLTF_Extension;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#asset
typedef struct {
    char* copyright;
    char* generator;
    char* version;
    char* minVersion;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Asset;

// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#buffers-and-buffer-views
typedef struct {
    void* data; // loaded uppon load buffer
    char* name;
    unsigned long long size;
    char* URI;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Buffer;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#buffers-and-buffer-views
typedef struct {
    char* name;
    GLTF_BufferViewType type;
    GLTF_Buffer* buffer;
    unsigned long long offset;
    unsigned long long size;
    unsigned long long stride;
    void* data;
    char* extras;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
} GLTF_BufferView;

// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#sparse-accessors
typedef struct {
    unsigned long long count;
    GLTF_BufferView* indicesBufferView;
    unsigned long long indicesByteOffset;
    GLTF_ComponentType indicesComponentType;
    GLTF_BufferView* valuesBufferView;
    unsigned long long valuesByteOffset;
} GLTF_SparseAccessor;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#accessors
typedef struct {
    char* name;
    GLTF_ComponentType componentType;
    int normalized;
    GLTF_Type type;
    unsigned long long offset;
    unsigned long long count;
    GLTF_BufferView* bufferView;
    int hasMin;
    int hasMax;
    float min[16]; // even when other types, get's converted to float
    float max[16]; // even when other types, get's converted to float
    int isSparse;
    GLTF_SparseAccessor sparse;
    unsigned long long stride;
    char* extras;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
} GLTF_Accessor;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_mesh_primitive_attributes
typedef struct {
    char* name;
    GLTF_AttributeType type;
    int index;
    GLTF_Accessor* data;
} GLTF_Attribute;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_mesh_primitive_targets
typedef struct {
    unsigned long long attributesCount;
    GLTF_Attribute* attributes;
} GLTF_MorphTarget;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_animation_samplers
typedef struct {
    GLTF_Accessor* input;
    GLTF_Accessor* output;
    GLTF_InterpolationType interpolation;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_AnimationSampler;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_animation_channels
typedef struct {
    GLTF_AnimationSampler* sampler;
    GLTF_Node* targetNode;
    GLTF_AnimationPathType targetPath;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_AnimationChannel;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#reference-animation
typedef struct {
    char* name;
    GLTF_AnimationSampler* samplers;
    unsigned long long samplersCount;
    GLTF_AnimationChannel* channels;
    unsigned long long channelsCount;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Animation;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_camera_perspective
typedef struct {
    int hasAspectRatio;
    float aspectRatio;
    float yFOV;
    int hasZFar;
    float zFar;
    float zNear;
    char* extras;
} GLTF_CameraPerspective;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#_camera_orthographic
typedef struct {
    float xMag;
    float yMag;
    float zFar;
    float zNear;
    char* extras;
} GLTF_CameraOrthographic;

/// GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#reference-camera
typedef struct {
    char* name;
    GLTF_CameraType type;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    union {
        GLTF_CameraPerspective perspective;
        GLTF_CameraOrthographic orthographic;
    } data;
    char* extras;
} GLTF_Camera;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#images
typedef struct {
    char* name;
    char* URI;
    GLTF_BufferView* bufferView;
    char* mime_type;
    char* extras;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
} GLTF_Image;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#samplers
typedef struct {
    char* name;
    GLTF_FilterType magFilter;
    GLTF_FilterType minFilter;
    GLTF_WrapMode wrapS; // default repeat
    GLTF_WrapMode wrapT; // default repeat
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_ImageSampler;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#textures
typedef struct {
    char* name;
    GLTF_Image* image;
    GLTF_ImageSampler* sampler;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Texture;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#texture-data
typedef struct {
    GLTF_Texture* texture;
    int texCoord;
    float scale;
    float strength;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
} GLTF_TextureView;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#metallic-roughness-material
typedef struct {
    GLTF_TextureView baseColorTexture;
    GLTF_TextureView metallicRoughnessTexture;
    float baseColor[4];
    float metallicFactor;
    float roughnessFactor;
} GLTF_PBRMetallicRoughness;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#materials
typedef struct {
    char* name;
    GLTF_PBRMetallicRoughness PBRmetallicRoughness;
    GLTF_TextureView normalTexture;
    GLTF_TextureView occlusionTexture;
    GLTF_TextureView emissiveTexture;
    float emissiveFactor[3];
    GLTF_AlphaMode alphaMode;
    float alphaCutoff;
    int doubleSided;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Material;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#reference-mesh-primitive
typedef struct {

    GLTF_PrimitiveType mode;
    GLTF_Accessor* indices;
    GLTF_Material* material;
    unsigned long long attributesCount;
    GLTF_Attribute* attributes;
    unsigned long long targetsCount;
    GLTF_MorphTarget* targets;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Primitive;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#meshes
typedef struct {
    char* name;
    unsigned long long primitivesCount;
    GLTF_Primitive* primitives;
    unsigned long long weightsCount;
    float* weights;
    unsigned long long targetNamesCount;
    char** targetNames;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Mesh;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#reference-skin
typedef struct {
    char* name;
    unsigned long long jointsCount;
    GLTF_Node** joints;
    GLTF_Node* skeleton;
    GLTF_Accessor* inverseBindMatrices;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Skin;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#scenes
typedef struct {
    char* name;
    unsigned long long nodesCount;
    GLTF_Node** nodes;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
} GLTF_Scene;

/// @brief GLTF 2.0 specification https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#reference-node
struct GLTF_Node {
    char* name;
    GLTF_Node* parent;
    unsigned long long childrenCount;
    GLTF_Node** children;
    GLTF_Skin* skin;
    GLTF_Mesh* mesh;
    GLTF_Camera* camera;
    unsigned long long weightsCount;
    float* weights;
    float translation[3];
    float rotation[4];
    float scale[3];
    int hasMatrix;
    float matrix[16];
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char* extras;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// API structs
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct {
    const char* path;                   // the path on disk
    void* bin;                          // glb bin data, if applicable
    unsigned long long binSize;         // glb bin size, if applicable
    GLTF_FileType type;                 // 0: GLB, 1: glTF
    unsigned int jsonTkCount;           // holds how many tokens the json has
    const char* json;                   // json data, for latter reference
    unsigned long long jsonSize;        // json data size, for latter reference
} GLTF_FileInfo;

/// @brief final structure for the parsed data
typedef struct {
    GLTF_FileInfo fileInfo;
    GLTF_Asset asset;
    unsigned long long accessorsCount;
    GLTF_Accessor* accessors;
    unsigned long long bufferViewsCount;
    GLTF_BufferView* bufferViews;
    unsigned long long buffersCount;
    GLTF_Buffer* buffers;
    unsigned long long animationsCount;
    GLTF_Animation* animations;
    unsigned long long camerasCount;
    GLTF_Camera* cameras;
    unsigned long long imagesCount;
    GLTF_Image* images;
    unsigned long long materialsCount;
    GLTF_Material* materials;
    unsigned long long meshesCount;
    GLTF_Mesh* meshes;
    unsigned long long nodesCount;
    GLTF_Node* nodes;
    unsigned long long imageSamplersCount;
    GLTF_ImageSampler* imageSamplers;
    unsigned long long scenesCount;
    GLTF_Scene* scenes;
    GLTF_Scene* scene;
    unsigned long long texturesCount;
    GLTF_Texture* textures;
    unsigned long long skinsCount;
    GLTF_Skin* skins;
    unsigned long long extensionsCount;
    GLTF_Extension* extensions;
    char** extensionsUsed;
    unsigned long long extensionsUsedCount;
    char** extensionsRequired;
    unsigned long long extensionsRequiredCount;
    char* extras;
} GLTF2;

#ifdef __cplusplus
}
#endif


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

#endif // GLTFPARSER_INCLUDED

#ifdef GLTFPARSER_IMPLEMENTATION
#undef GLTFPARSER_IMPLEMENTATION

#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef GLTF_ABORT_ON_ERROR
#include <assert.h>
#endif
#include <memm.h>
#include <jsmn/jsmn.h>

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


#ifdef __cplusplus
extern "C" {
#endif

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// macros

/// @macro for checking token type
#define CHECK_TKTYPE(tk, tktype) if ((tk).type != (tktype)) { return GLTF2_ERR_INVALID_JSON_TOKEN_TYPE; }

/// @macro for checking token key
#define CHECK_TKKEY(tk) if ((tk).type != JSMN_STRING || (tk).size == 0) { return GLTF2_ERR_INVALID_JSON_TOKEN_KEY; }

/// @macro for converting token index to pointer
#define PTR_TO_INDEX(type, idx) ((type*)((idx) < 0 ? ~0ULL : (unsigned long long)(idx) + 1))

/// @macro for fixing pointer index (logs error if invalid index)
#define PTR_FIX(var, data, size) do { \
    if (var) { \
        unsigned long long index = (unsigned long long)((unsigned long long)var - 1); \
        if (index >= size) { \
            internal_log_error("Invalid pointer index %zu (max %zu)", index, size); \
            return -1; \
        } \
        var = &(data)[index]; \
    } \
} while (0)

/// @macro for fixing pointer index with error if invalid (required), pointer must be non-null
#define PTR_FIX_REQUIRED(var, data, size) do { \
    unsigned long long index = (unsigned long long)((unsigned long long)var - 1); \
    if (!var || index >= size) { \
        internal_log_error("Required pointer invalid (index %zu, max %zu)", index, size); \
        return -1; \
    } \
    var = &(data)[index]; \
} while (0)

/// @macro expected GLB header size
#define GLB_HEADER_SIZE 12

/// @macro expected GLB header chunk size
#define GLB_CHUNK_HEADER_SIZE 8

/// @macro little-endian "glTF" 
#define GLB_MAGIC 0x46546C67 

/// @macro "JSON" em little-endian
#define JSON_CHUNK_TYPE 0x4E4F534A

/// @macro little-endian "BIN"
#define BIN_CHUNK_TYPE 0x004E4942

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// error

/// @brief hold all errors that has happened when parsing
static char s_gErrors[GLTF_LOG_BUFFER_SIZE] = { 0 };

static void internal_log_error(const char* format, ...) {
	va_list args;
	va_start(args, format);

	unsigned long long currentLen = strlen(s_gErrors);
	unsigned long long remainingSpace = GLTF_LOG_BUFFER_SIZE - currentLen - 1; // -1 for null terminator

	if (remainingSpace > 1) {  // need space for at least 1 char + null terminator
		if (currentLen > 0) {
			s_gErrors[currentLen] = '\n';
			currentLen++;
			remainingSpace--;
		}

		vsnprintf(s_gErrors + currentLen, remainingSpace, format, args);
		s_gErrors[GLTF_LOG_BUFFER_SIZE - 1] = '\0'; // ensure null-termination
	}
	va_end(args);
}

/// @brief redirects the error to either abort or continue based on the GLTF_ABORT_ON_ERROR flag
static void internal_log_handle_error(const char* msg) {
	#ifdef GLTF_ABORT_ON_ERROR
		fprintf(stderr, "[GLTF:ABORT] %s\n", msg);
    	abort();
	#else
    	internal_log_error(msg);
	#endif
}

/// @brief checks if the expression is true, if not it logs the error and returns -1
#define GLTF_CHECK(exp, msg) do { if (!(exp)) { internal_log_handle_error(msg); return -1; } } while (0)

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// private (json utility)

static int json_strncmp(const char* data, const jsmntok_t* tok, const char* str) {
	if (tok->type != JSMN_STRING) return -1;

    unsigned long long strLen = strlen(str);
    unsigned long long nameLength = (unsigned long long)(tok->end - tok->start);
    if (nameLength != strLen) return -1;

    return gltf_strncmp_impl(data + tok->start, str, strLen);
}

static int json_to_bool(const char* data, const jsmntok_t* tok) {
	int size = (int)(tok->end - tok->start);
	return size == 4 && gltf_memory_cmp(data + tok->start, "true", 4) == 0;
}

static int json_to_int(const char* data, const jsmntok_t* tok) {
	if (tok->type != JSMN_PRIMITIVE) return -1;

	char tmp[128];
	int size = (unsigned long long)(tok->end - tok->start) < sizeof(tmp) ? (int)(tok->end - tok->start) : (int)(sizeof(tmp) - 1);
	gltf_strncpy_impl(tmp, (const char*)data + tok->start, size);
	tmp[size] = 0;
	return atoi(tmp);
}

static float json_to_float(const char* data, const jsmntok_t* tok) {
	if (tok->type != JSMN_PRIMITIVE) return -1;

	char tmp[128];
	int size = (unsigned long long)(tok->end - tok->start) < sizeof(tmp) ? (int)(tok->end - tok->start) : (int)(sizeof(tmp) - 1);
	gltf_strncpy_impl(tmp, (const char*)data + tok->start, size);
	tmp[size] = 0;
	return (float)atof(tmp);
}

static unsigned long long json_to_size(const char* data, const jsmntok_t* tok) {
	if (tok->type != JSMN_PRIMITIVE) return -1;

	char tmp[128];
	int size = (unsigned long long)(tok->end - tok->start) < sizeof(tmp) ? (int)(tok->end - tok->start) : (int)(sizeof(tmp) - 1);
	gltf_strncpy_impl(tmp, (const char*)data + tok->start, size);
	tmp[size] = 0;
	long long res = atoll(tmp);
	return res < 0 ? 0 : (unsigned long long)res;
}

static int json_parse_string(const char* data, const jsmntok_t* tokens, int i, char** outString) {
	if (tokens[i].type != JSMN_STRING) return -1;

	int size = (int)(tokens[i].end - tokens[i].start);
	char* result = (char*)m_malloc(size + 1);
	if (!result) return -1;

	gltf_strncpy_impl(result, (const char*)data + tokens[i].start, size);
	result[size] = 0;
	*outString = result;
	return i + 1;
}

static int json_parse_array(const char* data, const jsmntok_t* tokens, int i, unsigned long long elementSize, void** outArr, unsigned long long* outSize) { 
	if (tokens[i].type != JSMN_ARRAY) return -1;

	int size = tokens[i].size;
	void* result = m_malloc(elementSize * size);
	if (!result) return -1;

	*outArr = result;
	*outSize = size;
	return i + 1;
}

static int json_parse_array_float(const char* data, const jsmntok_t* tokens, int i, float* outArray, int size) {
	if (tokens[i].type != JSMN_ARRAY) return -1;
	if (tokens[i].size != size) return -1;

	++i;
	for (int j = 0; j < size; ++j) {
		if (tokens[i].type != JSMN_PRIMITIVE) return -1;
		outArray[j] = json_to_float(data, tokens + i);
		++i;
	}
	return i;
}

static int json_parse_array_string(const char* data, const jsmntok_t* tokens, int i, char*** outArr, unsigned long long* outSize) {
	if (tokens[i].type != JSMN_ARRAY) return -1;
	i = json_parse_array(data, tokens, i, sizeof(char*), (void**)outArr, outSize);
	if (i < 0) return i;

	for (unsigned long long j = 0; j < *outSize; ++j) {
		i = json_parse_string(data, tokens, i, j + (*outArr));
		if (i < 0) return i;
	}
	return i;
}

static int json_parse_skip(const jsmntok_t* tokens, int i) {
	int end = i + 1;

	while (i < end) {
		switch (tokens[i].type)
		{
			case JSMN_OBJECT: { end += tokens[i].size * 2; break; }
			case JSMN_ARRAY: { end += tokens[i].size; break; }
			case JSMN_PRIMITIVE:
			case JSMN_STRING: break;
			default: return -1;
		}
		i++;
	}
	return i;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// private (utility)

/// @brief releases the the model's extension
static void internal_free_extensions(GLTF_Extension* extensions, unsigned long long count) {
    for (unsigned long long i = 0; i < count; i++) {
        m_free(extensions[i].name);
        m_free(extensions[i].data);
    }
    m_free(extensions);
}

/// @brief release  the model's attributes
static void internal_free_attributes(GLTF_Attribute* attributes, unsigned long long count) {
    for (unsigned long long i = 0; i < count; i++) m_free(attributes[i].name);
    m_free(attributes);
}

/// @brief converts to base64 values
static int internal_base64_value(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

/// @brief decodes exactly `size` bytes
static void* internal_decode_base64(const char* src, unsigned long long size) {
    unsigned char* out = (unsigned char*)m_malloc(size);
    if (!out) return NULL;

    unsigned int acc = 0;
    int bits = 0;
    for (unsigned long long n = 0; n < size; ) {
        if (*src == '\\') { src++; continue; } // JSON may write '/' as "\/"
        int v = internal_base64_value(*src++);
        if (v < 0) { m_free(out); return NULL; } // also catches a short string
        acc = (acc << 6) | (unsigned int)v;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out[n++] = (unsigned char)(acc >> bits);
        }
    }
    return out;
}

/// @brief decodes "\/" and %XX in place
static void internal_decode_uri(char* s) {
    char* out = s;
    while (*s) {
        if (s[0] == '\\' && s[1] == '/') { s++; continue; }
        if (s[0] == '%' && isxdigit((unsigned char)s[1]) && isxdigit((unsigned char)s[2])) {
            char hex[3] = { s[1], s[2], '\0' };
            *out++ = (char)strtoul(hex, NULL, 16);
            s += 3;
            continue;
        }
        *out++ = *s++;
    }
    *out = '\0';
}

/// @brief reads a file located relative to the .gltf file
static int internal_load_external(const char* gltfPath, const char* uri, void** outData, unsigned long long* outSize) {
    const char* slash = strrchr(gltfPath, '/');
    const char* backslash = strrchr(gltfPath, '\\');
    if (!slash || (backslash && backslash > slash)) slash = backslash;
    size_t dirLen = slash ? (size_t)(slash - gltfPath) + 1 : 0;

    size_t uriLen = strlen(uri);
    char* full = (char*)m_malloc(dirLen + uriLen + 1);
    if (!full) return -1;
    memcpy(full, gltfPath, dirLen);
    memcpy(full + dirLen, uri, uriLen + 1);
    internal_decode_uri(full + dirLen);

    int ok = gltf_fileread(full, outSize, outData);
    if (!ok) internal_log_error("Failed to read buffer file: %s", full);
    m_free(full);
    return ok ? 0 : -1;
}

/// @brief load the buffers from the model bin
static int internal_load_buffers(GLTF2* model) {
    for (unsigned long long i = 0; i < model->buffersCount; i++) {
        GLTF_Buffer* b = &model->buffers[i];
        if (b->size == 0) return -1;

        if (!b->URI) { // only the first buffer of a GLB may omit the URI
            if (i != 0 || !model->fileInfo.bin || model->fileInfo.binSize < b->size) return -1;
            b->data = model->fileInfo.bin;
        }
        else if (strncmp(b->URI, "data:", 5) == 0) {
            const char* comma = strchr(b->URI, ',');
            if (!comma || !strstr(b->URI, "base64")) return -1;
            b->data = internal_decode_base64(comma + 1, b->size);
            if (!b->data) return -1;
        }
        else {
            unsigned long long fileSize = 0;
            if (internal_load_external(model->fileInfo.path, b->URI, &b->data, &fileSize) < 0) return -1;
            if (fileSize < b->size) return -1;
        }
    }

    for (unsigned long long i = 0; i < model->bufferViewsCount; i++) {
        GLTF_BufferView* v = &model->bufferViews[i];
        if (v->offset > v->buffer->size || v->size > v->buffer->size - v->offset) return -1;
        v->data = (unsigned char*)v->buffer->data + v->offset;
    }
    return 0;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// private (gltf parsing)

static GLTF_ComponentType internal_json_to_component_type(const char* data, const jsmntok_t* tok) {
	int type = json_to_int(data, tok);

	switch (type) {
		case 5120: return ComponentType_Byte;
		case 5121: return ComponentType_Unsigned_Byte;
		case 5122: return ComponentType_Short;
		case 5123: return ComponentType_Unsigned_Short;
		case 5125: return ComponentType_Unsigned_Int;
		case 5126: return ComponentType_Float;
	}

	internal_log_error("An invalid component type has been parsed");
	return (GLTF_ComponentType)0;
}

static int internal_parse_extras(const char* data, const jsmntok_t* tokens, int tkindex, char** outExtra) {
	unsigned long long start = tokens[tkindex].start;
	unsigned long long size = tokens[tkindex].end - start;
	*outExtra = (char*)m_malloc(size + 1);
	GLTF_CHECK(*outExtra, "Failed to allocate memory for extra data parsing");
	memset(*outExtra, 0, size+1);

	gltf_strncpy_impl(*outExtra, (const char*)data + start, size);
	(*outExtra)[size] = '\0';

	tkindex = json_parse_skip(tokens, tkindex);
	return tkindex;
}

static int internal_parse_unprocessed_extension(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Extension* outExtension) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_STRING, "Unpprocessed extension token is not a string");
	GLTF_CHECK(tokens[tkindex + 1].type == JSMN_OBJECT, "Unprocessed extension token value is not an object");

	unsigned long long nameLength = tokens[tkindex].end - tokens[tkindex].start;
	outExtension->name = (char*)m_malloc(nameLength + 1);
	GLTF_CHECK(outExtension->name, "Failed to allocate memory for unprocessed extension name");
	memset(outExtension->name, 0, nameLength + 1);

	gltf_strncpy_impl(outExtension->name, (const char*)data + tokens[tkindex].start, nameLength);
	outExtension->name[nameLength] = 0;
	tkindex++;

	unsigned long long start = tokens[tkindex].start;
	unsigned long long size = tokens[tkindex].end - start;
	outExtension->data =  (char*)m_malloc(size+1);
	GLTF_CHECK(outExtension->data, "Failed to allocate memory for unprocessed extension data");
	memset(outExtension->data, 0, size + 1);

	gltf_strncpy_impl(outExtension->data, (const char*)data + start, size);
	outExtension->data[size] = '\0';
	tkindex = json_parse_skip(tokens, tkindex);
	return tkindex;
}

static int internal_parse_unprocessed_extensions(const char* data, const jsmntok_t* tokens, int tkindex, unsigned long long* outextensionsCount, GLTF_Extension** outExtensions) {
	++tkindex;
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");

	int extensionsSize = tokens[tkindex].size;
	*outextensionsCount = 0;
	*outExtensions = (GLTF_Extension*)m_malloc(sizeof(GLTF_Extension) * extensionsSize);
	GLTF_CHECK((*outExtensions), "Failed to allocate memory for extensions");
	memset(*outExtensions, 0, sizeof(GLTF_Extension) * extensionsSize); // initialize all extensions to zero

	++tkindex;
	for (int j = 0; j < extensionsSize; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		unsigned long long extensionIndex = (*outextensionsCount)++;
		GLTF_Extension* extension = &((*outExtensions)[extensionIndex]);
		tkindex = internal_parse_unprocessed_extension(data, tokens, tkindex, extension);

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_json_parse_accessor_sparse(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_SparseAccessor* outAccessor) {
    GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
    int size = tokens[tkindex].size;
    ++tkindex;

    for (int j = 0; j < size; ++j) {
        GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");
        
		if (json_strncmp(data, tokens + tkindex, "count") == 0) {
            ++tkindex;
            outAccessor->count = json_to_size(data, tokens + tkindex);
            ++tkindex;
        } 
		else if (json_strncmp(data, tokens + tkindex, "indices") == 0) {
            ++tkindex;
            GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
            int indicesSize = tokens[tkindex].size;
            ++tkindex;

            for (int k = 0; k < indicesSize; ++k) {
                GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");
                
				if (json_strncmp(data, tokens + tkindex, "bufferView") == 0) {
                    ++tkindex;
                    outAccessor->indicesBufferView = PTR_TO_INDEX(GLTF_BufferView, json_to_int(data, tokens + tkindex));
                    ++tkindex;
                } 
				else if (json_strncmp(data, tokens + tkindex, "byteOffset") == 0) {
                    ++tkindex;
                    outAccessor->indicesByteOffset = json_to_size(data, tokens + tkindex);
                    ++tkindex;
                } 
				else if (json_strncmp(data, tokens + tkindex, "componentType") == 0) {
                    ++tkindex;
                    outAccessor->indicesComponentType = internal_json_to_component_type(data, tokens + tkindex);
                    ++tkindex;
                } 
				else {
                    tkindex = json_parse_skip(tokens, tkindex + 1);
                }

                if (tkindex < 0) return tkindex;
            }
        } 
		
		else if (json_strncmp(data, tokens + tkindex, "values") == 0) {
            ++tkindex;
            GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
            int valuesSize = tokens[tkindex].size;
            ++tkindex;

            for (int k = 0; k < valuesSize; ++k) {
                GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");
                
				if (json_strncmp(data, tokens + tkindex, "bufferView") == 0) {
                    ++tkindex;
                    outAccessor->valuesBufferView = PTR_TO_INDEX(GLTF_BufferView, json_to_int(data, tokens + tkindex));
                    ++tkindex;
                } 
				else if (json_strncmp(data, tokens + tkindex, "byteOffset") == 0) {
                    ++tkindex;
                    outAccessor->valuesByteOffset = json_to_size(data, tokens + tkindex);
                    ++tkindex;
                }
				else {
                    tkindex = json_parse_skip(tokens, tkindex + 1);
                }
                
				if (tkindex < 0) return tkindex;
            }
        } 
		
		else {
            tkindex = json_parse_skip(tokens, tkindex + 1);
        }

        if (tkindex < 0) return tkindex;
    }

    return tkindex;
}

static int internal_parse_json_accessor(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Accessor* outAccessor) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outAccessor->name);
		}

		else if (json_strncmp(data, tokens + tkindex, "bufferView") == 0) { 
			++tkindex;
			outAccessor->bufferView = PTR_TO_INDEX(GLTF_BufferView, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "byteOffset") == 0) {
			++tkindex;
			outAccessor->offset = json_to_size(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "componentType") == 0) {
			++tkindex; 
			outAccessor->componentType = internal_json_to_component_type(data, tokens + tkindex); 
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "normalized") == 0) { 
			++tkindex;
			outAccessor->normalized = json_to_bool(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "count") == 0) { 
			++tkindex;
			outAccessor->count = json_to_size(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "type") == 0) {
			++tkindex;

			if (json_strncmp(data, tokens + tkindex, "SCALAR") == 0) outAccessor->type = Type_Scalar; 
			else if (json_strncmp(data, tokens + tkindex, "VEC2") == 0) outAccessor->type = Type_Vec2;
			else if (json_strncmp(data, tokens + tkindex, "VEC3") == 0) outAccessor->type = Type_Vec3;
			else if (json_strncmp(data, tokens + tkindex, "VEC4") == 0) outAccessor->type = Type_Vec4;
			else if (json_strncmp(data, tokens + tkindex, "MAT2") == 0) outAccessor->type = Type_Mat2; 
			else if (json_strncmp(data, tokens + tkindex, "MAT3") == 0) outAccessor->type = Type_Mat3; 
			else if (json_strncmp(data, tokens + tkindex, "MAT4") == 0) outAccessor->type = Type_Mat4;

			++tkindex;
		}

		else if (json_strncmp(data, tokens + tkindex, "sparse") == 0) { 
			outAccessor->isSparse = 1;
			tkindex = internal_json_parse_accessor_sparse(data, tokens, tkindex + 1, &outAccessor->sparse);
		}
		else if (json_strncmp(data, tokens + tkindex, "min") == 0) { 
			++tkindex; 
			outAccessor->hasMin = 1;
			tkindex = json_parse_array_float(data, tokens, tkindex, outAccessor->min, tokens[tkindex].size > 16 ? 16 : tokens[tkindex].size);
		}
		else if (json_strncmp(data, tokens + tkindex, "max") == 0) { 
			++tkindex;
			outAccessor->hasMax = 1;
			tkindex = json_parse_array_float(data, tokens, tkindex, outAccessor->max, tokens[tkindex].size > 16 ? 16 : tokens[tkindex].size);
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outAccessor->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outAccessor->extensionsCount, &outAccessor->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1); 
		}
		if (tkindex < 0) return tkindex;
	}

	return tkindex;
}

static int internal_parse_accessors(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Accessor), (void**)&outData->accessors, &outData->accessorsCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->accessorsCount; ++j) {
		tkindex = internal_parse_json_accessor(data, tokens, tkindex, &outData->accessors[j]);
		if (tkindex < 0) return tkindex;
	}

	return tkindex;
}

static int internal_parse_asset(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Asset* outAsset) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "copyright") == 0) tkindex = json_parse_string(data, tokens, tkindex + 1, &outAsset->copyright); 
		else if (json_strncmp(data, tokens + tkindex, "generator") == 0) tkindex = json_parse_string(data, tokens, tkindex + 1, &outAsset->generator);
		else if (json_strncmp(data, tokens + tkindex, "version") == 0) tkindex = json_parse_string(data, tokens, tkindex + 1, &outAsset->version);
		else if (json_strncmp(data, tokens + tkindex, "minVersion") == 0) tkindex = json_parse_string(data, tokens, tkindex + 1, &outAsset->minVersion);
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outAsset->extras);
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outAsset->extensionsCount, &outAsset->extensions);
		else tkindex = json_parse_skip(tokens, tkindex + 1); 

		if (tkindex < 0) return tkindex;
	}

	GLTF_CHECK(!(outAsset->version && atof(outAsset->version) < 2), "Legacy GLTF is not supported");
	return tkindex;
}

static int internal_parse_buffer_view(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_BufferView* outBufferView) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outBufferView->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "buffer") == 0) {
			++tkindex; 
			outBufferView->buffer = PTR_TO_INDEX(GLTF_Buffer, json_to_int(data, tokens + tkindex)); 
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "byteOffset") == 0) { 
			++tkindex; 
			outBufferView->offset = json_to_size(data, tokens + tkindex); 
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "byteLength") == 0) { 
			++tkindex; outBufferView->size = json_to_size(data, tokens + tkindex); ++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "byteStride") == 0) { 
			++tkindex;
			outBufferView->stride = json_to_size(data, tokens + tkindex);
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "target") == 0) { 
			++tkindex; 
			outBufferView->type = (GLTF_BufferViewType)json_to_int(data, tokens + tkindex); 
			tkindex++;
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outBufferView->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outBufferView->extensionsCount, &outBufferView->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}

	return tkindex;
}

static int internal_parse_bufferviews(const char* data, const jsmntok_t* tokens, int i, GLTF2* outData) {
	i = json_parse_array(data, tokens, i, sizeof(GLTF_BufferView), (void**)&outData->bufferViews, &outData->bufferViewsCount);
	if (i < 0) return i;

	for (unsigned long long j = 0; j < outData->bufferViewsCount; ++j) {
		i = internal_parse_buffer_view(data, tokens, i, &outData->bufferViews[j]);
		if (i < 0) return i;
	}
	return i;
}

static int internal_parse_buffer(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Buffer* outBuffer) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outBuffer->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "byteLength") == 0) {
			++tkindex;
			outBuffer->size = json_to_size(data, tokens + tkindex);
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "uri") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outBuffer->URI);
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outBuffer->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outBuffer->extensionsCount, &outBuffer->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_buffers(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Buffer), (void**)&outData->buffers, &outData->buffersCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->buffersCount; ++j) {
		tkindex = internal_parse_buffer(data, tokens, tkindex, &outData->buffers[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_animation_sampler(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_AnimationSampler* outSampler) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "input") == 0) { 
			++tkindex; 
			outSampler->input = PTR_TO_INDEX(GLTF_Accessor, json_to_int(data, tokens + tkindex)); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "output") == 0) { 
			++tkindex;
			outSampler->output = PTR_TO_INDEX(GLTF_Accessor, json_to_int(data, tokens + tkindex));
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "interpolation") == 0) {
			++tkindex;
			if (json_strncmp(data, tokens + tkindex, "LINEAR") == 0) outSampler->interpolation = InterpolationType_Linear;
			else if (json_strncmp(data, tokens + tkindex, "STEP") == 0) outSampler->interpolation = InterpolationType_Step;
			else if (json_strncmp(data, tokens + tkindex, "CUBICSPLINE") == 0) outSampler->interpolation = InterpolationType_CubicSpline; 
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outSampler->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) { 
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outSampler->extensionsCount, &outSampler->extensions);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1); 
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_animation_channel(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_AnimationChannel* outChannel) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "sampler") == 0) { 
			++tkindex; outChannel->sampler = PTR_TO_INDEX(GLTF_AnimationSampler, json_to_int(data, tokens + tkindex));
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "target") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
			int target_size = tokens[tkindex].size;
			++tkindex;

			for (int k = 0; k < target_size; ++k) {
				GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

				if (json_strncmp(data, tokens + tkindex, "node") == 0) { 
					++tkindex; outChannel->targetNode = PTR_TO_INDEX(GLTF_Node, json_to_int(data, tokens + tkindex)); ++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "path") == 0) {
					++tkindex;
					if (json_strncmp(data, tokens + tkindex, "translation") == 0) outChannel->targetPath = AnimationPathType_Translation; 
					else if (json_strncmp(data, tokens + tkindex, "rotation") == 0) outChannel->targetPath = AnimationPathType_Rotation; 
					else if (json_strncmp(data, tokens + tkindex, "scale") == 0) outChannel->targetPath = AnimationPathType_Scale;
					else if (json_strncmp(data, tokens + tkindex, "weights") == 0) outChannel->targetPath = AnimationPathType_Weights; 
					++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
					tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outChannel->extras);
				}
				else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) { 
					tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outChannel->extensionsCount, &outChannel->extensions);
				}
				else { 
					tkindex = json_parse_skip(tokens, tkindex + 1);
				}

				if (tkindex < 0) return tkindex;
			}
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_animation(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Animation* outAnimation) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outAnimation->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "samplers") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(GLTF_AnimationSampler), (void**)&outAnimation->samplers, &outAnimation->samplersCount);
			if (tkindex < 0) return tkindex;

			for (unsigned long long k = 0; k < outAnimation->samplersCount; ++k) {
				tkindex = internal_parse_animation_sampler(data, tokens, tkindex, &outAnimation->samplers[k]);
				if (tkindex < 0) return tkindex;
			}
		}
		else if (json_strncmp(data, tokens + tkindex, "channels") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(GLTF_AnimationChannel), (void**)&outAnimation->channels, &outAnimation->channelsCount);
			if (tkindex < 0) return tkindex;

			for (unsigned long long k = 0; k < outAnimation->channelsCount; ++k) {
				tkindex = internal_parse_animation_channel(data, tokens, tkindex, &outAnimation->channels[k]);
				if (tkindex < 0) return tkindex;
			}
		}

		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outAnimation->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) { 
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outAnimation->extensionsCount, &outAnimation->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) { return tkindex; }
	}
	return tkindex;
}

static int internal_parse_animations(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Animation), (void**)&outData->animations, &outData->animationsCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->animationsCount; ++j) {
		tkindex = internal_parse_animation(data, tokens, tkindex, &outData->animations[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_camera(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Camera* outCamera) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outCamera->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "perspective") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
			int data_size = tokens[tkindex].size;
			++tkindex;

			outCamera->type = CameraType_Perspective;

			for (int k = 0; k < data_size; ++k) {
				GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

				if (json_strncmp(data, tokens + tkindex, "aspectRatio") == 0) {
					++tkindex;
					outCamera->data.perspective.hasAspectRatio = 1;
					outCamera->data.perspective.aspectRatio = json_to_float(data, tokens + tkindex);
					++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "yfov") == 0) { 
					++tkindex;
					outCamera->data.perspective.yFOV = json_to_float(data, tokens + tkindex);
					++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "zfar") == 0) {
					++tkindex;
					outCamera->data.perspective.hasZFar = 1;
					outCamera->data.perspective.zFar = json_to_float(data, tokens + tkindex);
					++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "znear") == 0) { 
					++tkindex;
					outCamera->data.perspective.zNear = json_to_float(data, tokens + tkindex); 
					++tkindex; 
				}
				else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
					tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outCamera->data.perspective.extras);
				}
				else {
					tkindex = json_parse_skip(tokens, tkindex + 1); 
				}

				if (tkindex < 0)  return tkindex;
			}
		}
		else if (json_strncmp(data, tokens + tkindex, "orthographic") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
			int data_size = tokens[tkindex].size;
			++tkindex;
			outCamera->type = CameraType_Orthographic;

			for (int k = 0; k < data_size; ++k) {
				GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

				if (json_strncmp(data, tokens + tkindex, "xmag") == 0) { 
					++tkindex; 
					outCamera->data.orthographic.xMag = json_to_float(data, tokens + tkindex);
					++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "ymag") == 0) {
					++tkindex; 
					outCamera->data.orthographic.yMag = json_to_float(data, tokens + tkindex); 
					++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "zfar") == 0) { 
					++tkindex; 
					outCamera->data.orthographic.zFar = json_to_float(data, tokens + tkindex); 
					++tkindex; 
				}
				else if (json_strncmp(data, tokens + tkindex, "znear") == 0) {
					++tkindex; 
					outCamera->data.orthographic.zNear = json_to_float(data, tokens + tkindex);
					++tkindex;
				}
				else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
					tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outCamera->data.orthographic.extras);
				}
				else { 
					tkindex = json_parse_skip(tokens, tkindex + 1);
				}

				if (tkindex < 0) return tkindex;
			}
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outCamera->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) { 
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outCamera->extensionsCount, &outCamera->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0)  return tkindex;
	}
	return tkindex;
}

static int internal_parse_cameras(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Camera), (void**)&outData->cameras, &outData->camerasCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->camerasCount; ++j) {
		tkindex = internal_parse_camera(data, tokens, tkindex, &outData->cameras[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_image(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Image* outImage) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "uri") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outImage->URI);
		}
		else if (json_strncmp(data, tokens + tkindex, "bufferView") == 0) { 
			++tkindex; 
			outImage->bufferView = PTR_TO_INDEX(GLTF_BufferView, json_to_int(data, tokens + tkindex)); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "mimeType") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outImage->mime_type); 
		}
		else if (json_strncmp(data, tokens + tkindex, "name") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &outImage->name); 
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
			tkindex = internal_parse_extras(data , tokens, tkindex + 1, &outImage->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) { 
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outImage->extensionsCount, &outImage->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_images(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Image), (void**)&outData->images, &outData->imagesCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->imagesCount; ++j) {
		tkindex = internal_parse_image(data, tokens, tkindex, &outData->images[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_texture_view(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_TextureView* textureView) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	textureView->scale = 1.0f;
	textureView->strength = 1.0f;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "index") == 0) { 
			++tkindex; textureView->texture = PTR_TO_INDEX(GLTF_Texture, json_to_int(data, tokens + tkindex)); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "texCoord") == 0) { 
			++tkindex; 
			textureView->texCoord = json_to_int(data, tokens + tkindex);
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "scale") == 0) { 
			++tkindex; 
			textureView->scale = json_to_float(data, tokens + tkindex); ++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "strength") == 0) { 
			++tkindex; 
			textureView->strength = json_to_float(data, tokens + tkindex); ++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) { 
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &textureView->extensionsCount, &textureView->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1); 
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_pbr_metallic_roughness(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_PBRMetallicRoughness* pbr) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "metallicFactor") == 0) {
			++tkindex;
			pbr->metallicFactor = json_to_float(data, tokens + tkindex);
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "roughnessFactor") == 0) {
			++tkindex;
			pbr->roughnessFactor = json_to_float(data, tokens + tkindex);
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "baseColorFactor") == 0) {
			tkindex = json_parse_array_float(data, tokens, tkindex + 1, pbr->baseColor, 4);
		}
		else if (json_strncmp(data, tokens + tkindex, "baseColorTexture") == 0) {
			tkindex = internal_parse_texture_view(data, tokens, tkindex + 1, &pbr->baseColorTexture);
		}
		else if (json_strncmp(data, tokens + tkindex, "metallicRoughnessTexture") == 0) {
			tkindex = internal_parse_texture_view(data, tokens, tkindex + 1, &pbr->metallicRoughnessTexture);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_material(const char* data, jsmntok_t const* tokens, int tkindex, GLTF_Material* material) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < 4; ++j) {
		material->PBRmetallicRoughness.baseColor[j] = 1.0f;
	}

	material->normalTexture.scale = material->normalTexture.strength = 1.0f;
	material->occlusionTexture.scale = material->occlusionTexture.strength = 1.0f;
	material->emissiveTexture.scale = material->emissiveTexture.strength = 1.0f;
	material->PBRmetallicRoughness.baseColorTexture.scale = 1.0f;
	material->PBRmetallicRoughness.baseColorTexture.strength = 1.0f;
	material->PBRmetallicRoughness.metallicRoughnessTexture.scale = 1.0f;
	material->PBRmetallicRoughness.metallicRoughnessTexture.strength = 1.0f;
	material->PBRmetallicRoughness.metallicFactor = 1.0f;
	material->PBRmetallicRoughness.roughnessFactor = 1.0f;
	material->alphaCutoff = 0.5f;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) { 
			tkindex = json_parse_string(data, tokens, tkindex + 1, &material->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "pbrMetallicRoughness") == 0) { 
			tkindex = internal_parse_pbr_metallic_roughness(data, tokens, tkindex + 1, &material->PBRmetallicRoughness);
		}
		else if (json_strncmp(data, tokens + tkindex, "emissiveFactor") == 0) { 
			tkindex = json_parse_array_float(data, tokens, tkindex + 1, material->emissiveFactor, 3);
		}
		else if (json_strncmp(data, tokens + tkindex, "normalTexture") == 0) { 
			tkindex = internal_parse_texture_view(data, tokens, tkindex + 1, &material->normalTexture);
		}
		else if (json_strncmp(data, tokens + tkindex, "occlusionTexture") == 0) { 
			tkindex = internal_parse_texture_view(data, tokens, tkindex + 1, &material->occlusionTexture);
		}
		else if (json_strncmp(data, tokens + tkindex, "emissiveTexture") == 0) { 
			tkindex = internal_parse_texture_view(data, tokens, tkindex + 1, &material->emissiveTexture);
		}
		else if (json_strncmp(data, tokens + tkindex, "alphaCutoff") == 0) {
			++tkindex; 
			material->alphaCutoff = json_to_float(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "doubleSided") == 0) { 
			++tkindex;
			material->doubleSided = json_to_bool(data, tokens + tkindex);
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "alphaMode") == 0) {
			++tkindex;
			if (json_strncmp(data, tokens + tkindex, "OPAQUE") == 0) material->alphaMode = AlphaMode_Opaque; 
			else if (json_strncmp(data, tokens + tkindex, "MASK") == 0) material->alphaMode = AlphaMode_Mask; 
			else if (json_strncmp(data, tokens + tkindex, "BLEND") == 0) material->alphaMode = AlphaMode_Blend;
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &material->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &material->extensionsCount, &material->extensions);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1); 
		}

		if (tkindex < 0) return tkindex;
	}

	return tkindex;
}

static int internal_parse_materials(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Material), (void**)&outData->materials, &outData->materialsCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->materialsCount; ++j) {
		tkindex = internal_parse_material(data, tokens, tkindex, &outData->materials[j]);
		if (tkindex < 0) return tkindex;
	}

	return tkindex;
}

static void internal_parse_attribute_type(const char* name, GLTF_AttributeType* type, int* index) {
	if (*name == '_') {
		*type = AttributeType_Custom;
		return;
	}

	const char* us = gltf_strchr_impl(name, '_');
	unsigned long long len = us ? (unsigned long long)(us - name) : strlen(name);

	if (len == 8 && gltf_strncmp_impl(name, "POSITION", 8) == 0) *type = AttributeType_Position;
	else if (len == 6 && gltf_strncmp_impl(name, "NORMAL", 6) == 0) *type = AttributeType_Normal;
	else if (len == 7 && gltf_strncmp_impl(name, "TANGENT", 7) == 0) *type = AttributeType_Tangent;
	else if (len == 8 && gltf_strncmp_impl(name, "TEXCOORD", 8) == 0) *type = AttributeType_TexCoord;
	else if (len == 5 && gltf_strncmp_impl(name, "COLOR", 5) == 0) *type = AttributeType_Color;
	else if (len == 6 && gltf_strncmp_impl(name, "JOINTS", 6) == 0) *type = AttributeType_Joints;
	else if (len == 7 && gltf_strncmp_impl(name, "WEIGHTS", 7) == 0) *type = AttributeType_Weights;
	else *type = AttributeType_Invalid;

	if (us && *type != AttributeType_Invalid) {
		*index = atoi(us + 1);
		if (*index < 0) {
			*type = *type = AttributeType_Invalid;
			*index = 0;
		}
	}
}

static int internal_parse_attribute_list(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Attribute** attributes, unsigned long long* attributesCount) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");

	*attributesCount = tokens[tkindex].size;
	*attributes = (GLTF_Attribute*)m_malloc(sizeof(GLTF_Attribute) * (*attributesCount));
	memset(*attributes, 0, sizeof(GLTF_Attribute) * (*attributesCount));
	++tkindex;

	for (unsigned long long j = 0; j < *attributesCount; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		tkindex = json_parse_string(data, tokens, tkindex, &(*attributes)[j].name);
		if (tkindex < 0) return -1;
		GLTF_CHECK(attributes > 0, "There was an error when parsing attributes");

		internal_parse_attribute_type((*attributes)[j].name, &(*attributes)[j].type, &(*attributes)[j].index);
		(*attributes)[j].data = PTR_TO_INDEX(GLTF_Accessor, json_to_int(data, tokens + tkindex));
		++tkindex;
	}
	return tkindex;
}

static int internal_parse_primitive(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Primitive* primitive) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	primitive->mode = PrimitiveType_Triangles;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "mode") == 0) {
			++tkindex;
			primitive->mode = (GLTF_PrimitiveType)json_to_int(data, tokens + tkindex);
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "indices") == 0) {
			++tkindex;
			primitive->indices = PTR_TO_INDEX(GLTF_Accessor, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "material") == 0) {
			++tkindex;
			primitive->material = PTR_TO_INDEX(GLTF_Material, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "attributes") == 0) {
			tkindex = internal_parse_attribute_list(data, tokens, tkindex + 1, &primitive->attributes, &primitive->attributesCount);
		}
		else if (json_strncmp(data, tokens + tkindex, "targets") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(GLTF_MorphTarget), (void**)&primitive->targets, &primitive->targetsCount);
			if (tkindex  < 0) return tkindex;

			for (unsigned long long k = 0; k < primitive->targetsCount; ++k) {
				tkindex = internal_parse_attribute_list(data, tokens, tkindex, &primitive->targets[k].attributes, &primitive->targets[k].attributesCount);
				if (tkindex < 0) return tkindex;
			}
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &primitive->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &primitive->extensionsCount, &primitive->extensions);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_mesh(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Mesh* mesh) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &mesh->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "primitives") == 0) {
			tkindex = json_parse_array(data , tokens, tkindex + 1, sizeof(GLTF_Primitive), (void**)&mesh->primitives, &mesh->primitivesCount);
			if (tkindex < 0) return tkindex;

			for (unsigned long long prim_index = 0; prim_index < mesh->primitivesCount; ++prim_index) {
				tkindex = internal_parse_primitive(data, tokens, tkindex, &mesh->primitives[prim_index]);
				if (tkindex < 0) return tkindex;
			}
		}
		else if (json_strncmp(data, tokens + tkindex, "weights") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(float), (void**)&mesh->weights, &mesh->weightsCount);
			if (tkindex < 0) return tkindex;
			tkindex = json_parse_array_float(data, tokens, tkindex - 1, mesh->weights, (int)mesh->weightsCount);
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) { 
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &mesh->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &mesh->extensionsCount, &mesh->extensions); 
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1); 
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_meshes(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Mesh), (void**)&outData->meshes, &outData->meshesCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->meshesCount; ++j) {
		tkindex = internal_parse_mesh(data, tokens, tkindex, &outData->meshes[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_node(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Node* node) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	node->rotation[3] = 1.0f;
	node->scale[0] = 1.0f;
	node->scale[1] = 1.0f;
	node->scale[2] = 1.0f;
	node->matrix[0] = 1.0f;
	node->matrix[5] = 1.0f;
	node->matrix[10] = 1.0f;
	node->matrix[15] = 1.0f;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &node->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "children") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(GLTF_Node*), (void**)&node->children, &node->childrenCount);
			if (tkindex < 0) return tkindex;

			for (unsigned long long k = 0; k < node->childrenCount; ++k) {
				node->children[k] = PTR_TO_INDEX(GLTF_Node, json_to_int(data, tokens + tkindex));
				++tkindex;
			}
		}

		else if (json_strncmp(data, tokens + tkindex, "mesh") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_PRIMITIVE, "The expected unprocessed extension is not a json valid primitive");
			node->mesh = PTR_TO_INDEX(GLTF_Mesh, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "skin") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_PRIMITIVE, "The expected unprocessed extension is not a json valid primitive");
			node->skin = PTR_TO_INDEX(GLTF_Skin, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "camera") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_PRIMITIVE, "The expected unprocessed extension is not a json valid primitive");
			node->camera = PTR_TO_INDEX(GLTF_Camera, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "translation") == 0) { 
			tkindex = json_parse_array_float(data, tokens, tkindex + 1, node->translation, 3);
		}
		else if (json_strncmp(data, tokens + tkindex, "rotation") == 0) { 
			tkindex = json_parse_array_float(data, tokens, tkindex + 1, node->rotation, 4);
		}
		else if (json_strncmp(data, tokens + tkindex, "scale") == 0) { 
			tkindex = json_parse_array_float(data, tokens, tkindex + 1, node->scale, 3);
		}
		else if (json_strncmp(data, tokens + tkindex, "matrix") == 0) { 
			tkindex = json_parse_array_float(data, tokens, tkindex + 1, node->matrix, 16);
		}
		else if (json_strncmp(data, tokens + tkindex, "weights") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(float), (void**)&node->weights, &node->weightsCount);
			if (tkindex < 0) return tkindex;
			tkindex = json_parse_array_float(data, tokens, tkindex - 1, node->weights, (int)node->weightsCount);
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &node->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &node->extensionsCount, &node->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1); 
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_nodes(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Node), (void**)&outData->nodes, &outData->nodesCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->nodesCount; ++j) {
		tkindex = internal_parse_node(data, tokens, tkindex, &outData->nodes[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_image_sampler(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_ImageSampler* sampler) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	sampler->wrapS = WrapMode_Repeat;
	sampler->wrapT = WrapMode_Repeat;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &sampler->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "magFilter") == 0) {
			++tkindex; 
			sampler->magFilter = (GLTF_FilterType)json_to_int(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "minFilter") == 0) {
			++tkindex; sampler->minFilter = (GLTF_FilterType)json_to_int(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "wrapS") == 0) { 
			++tkindex; 
			sampler->wrapS = (GLTF_WrapMode)json_to_int(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "wrapT") == 0) { 
			++tkindex; 
			sampler->wrapT = (GLTF_WrapMode)json_to_int(data, tokens + tkindex); 
			++tkindex; 
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &sampler->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) { 
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &sampler->extensionsCount, &sampler->extensions);
		}
		else { 
			tkindex = json_parse_skip(tokens, tkindex + 1); 
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_image_samplers(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_ImageSampler), (void**)&outData->imageSamplers, &outData->imageSamplersCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->imageSamplersCount; ++j) {
		tkindex = internal_parse_image_sampler(data, tokens, tkindex, &outData->imageSamplers[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_skin(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Skin* skin) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &skin->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "joints") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(GLTF_Node*), (void**)&skin->joints, &skin->jointsCount);
			if (tkindex < 0) return tkindex;

			for (unsigned long long k = 0; k < skin->jointsCount; ++k) {
				skin->joints[k] = PTR_TO_INDEX(GLTF_Node, json_to_int(data, tokens + tkindex));
				++tkindex;
			}
		}
		else if (json_strncmp(data, tokens + tkindex, "skeleton") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_PRIMITIVE, "The expected unprocessed extension is not a json valid primitive");
			skin->skeleton = PTR_TO_INDEX(GLTF_Node, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "inverseBindMatrices") == 0) {
			++tkindex;
			GLTF_CHECK(tokens[tkindex].type == JSMN_PRIMITIVE, "The expected unprocessed extension is not a json valid primitive");
			skin->inverseBindMatrices = PTR_TO_INDEX(GLTF_Accessor, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &skin->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &skin->extensionsCount, &skin->extensions);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_skins(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Skin), (void**)&outData->skins, &outData->skinsCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->skinsCount; ++j) {
		tkindex = internal_parse_skin(data, tokens, tkindex, &outData->skins[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_scene(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Scene* scene) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j){
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &scene->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "nodes") == 0) {
			tkindex = json_parse_array(data, tokens, tkindex + 1, sizeof(GLTF_Node*), (void**)&scene->nodes, &scene->nodesCount);
			if (tkindex < 0) return tkindex;

			for (unsigned long long k = 0; k < scene->nodesCount; ++k) {
				scene->nodes[k] = PTR_TO_INDEX(GLTF_Node, json_to_int(data, tokens + tkindex));
				++tkindex;
			}
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &scene->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &scene->extensionsCount, &scene->extensions);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_scenes(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Scene), (void**)&outData->scenes, &outData->scenesCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->scenesCount; ++j) {
		tkindex = internal_parse_scene(data, tokens, tkindex, &outData->scenes[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_texture(const char* data, const jsmntok_t* tokens, int tkindex, GLTF_Texture* texture) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j){
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "name") == 0) {
			tkindex = json_parse_string(data, tokens, tkindex + 1, &texture->name);
		}
		else if (json_strncmp(data, tokens + tkindex, "sampler") == 0) {
			++tkindex;
			texture->sampler = PTR_TO_INDEX(GLTF_ImageSampler, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "source") == 0) {
			++tkindex;
			texture->image = PTR_TO_INDEX(GLTF_Image, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &texture->extras);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &texture->extensionsCount, &texture->extensions);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_textures(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	tkindex = json_parse_array(data, tokens, tkindex, sizeof(GLTF_Texture), (void**)&outData->textures, &outData->texturesCount);
	if (tkindex < 0) return tkindex;

	for (unsigned long long j = 0; j < outData->texturesCount; ++j) {
		tkindex = internal_parse_texture(data, tokens, tkindex, &outData->textures[j]);
		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static unsigned long long internal_get_components_number(GLTF_Type type) {
	switch (type)
	{
		case Type_Vec2: return 2;
		case Type_Vec3: return 3;
		case Type_Vec4: return 4;
		case Type_Mat2: return 4;
		case Type_Mat3: return 9;
		case Type_Mat4: return 16;
		case Type_Scalar: return 1;
	}
	return 1;
}

static unsigned long long internal_component_size(GLTF_ComponentType componentType) {
	switch (componentType)
	{
		case ComponentType_Byte: return 1;
		case ComponentType_Unsigned_Byte: return 1;
		case ComponentType_Short: return 2;
		case ComponentType_Unsigned_Short: return 2;
		case ComponentType_Unsigned_Int: return 4;
		case ComponentType_Float: return 4;
	}
	return 0; // invalid components
}

static unsigned long long internal_calculate_attribute_size(GLTF_Type type, GLTF_ComponentType componentType) {
	unsigned long long componentSize = internal_component_size(componentType);

	if (type == Type_Mat2 && componentSize == 1) return 8 * componentSize;
	else if (type == Type_Mat3 && (componentSize == 1 || componentSize == 2)) return 12 * componentSize;

	return componentSize * internal_get_components_number(type);
}

static int internal_fix_pointers(GLTF2* data) {
	// meshes pointers
	for (unsigned long long i = 0; i < data->meshesCount; ++i) {
		for (unsigned long long j = 0; j < data->meshes[i].primitivesCount; ++j) {
			PTR_FIX(data->meshes[i].primitives[j].indices, data->accessors, data->accessorsCount);
			PTR_FIX(data->meshes[i].primitives[j].material, data->materials, data->materialsCount);

			for (unsigned long long k = 0; k < data->meshes[i].primitives[j].attributesCount; ++k) {
				PTR_FIX(data->meshes[i].primitives[j].attributes[k].data, data->accessors, data->accessorsCount);
			}

			for (unsigned long long k = 0; k < data->meshes[i].primitives[j].targetsCount; ++k) {
				for (unsigned long long m = 0; m < data->meshes[i].primitives[j].targets[k].attributesCount; ++m) {
					PTR_FIX_REQUIRED(data->meshes[i].primitives[j].targets[k].attributes[m].data, data->accessors, data->accessorsCount);
				}
			}
		}
	}

	// accessors
	for (unsigned long long i = 0; i < data->accessorsCount; ++i) {
		PTR_FIX(data->accessors[i].bufferView, data->bufferViews, data->bufferViewsCount);

		if (data->accessors[i].isSparse) {
			PTR_FIX_REQUIRED(data->accessors[i].sparse.indicesBufferView, data->bufferViews, data->bufferViewsCount);
			PTR_FIX_REQUIRED(data->accessors[i].sparse.valuesBufferView, data->bufferViews, data->bufferViewsCount);
		}

		if (data->accessors[i].bufferView) {
			data->accessors[i].stride = data->accessors[i].bufferView->stride;
		}

		if (data->accessors[i].stride == 0) {
			data->accessors[i].stride = internal_calculate_attribute_size(data->accessors[i].type, data->accessors[i].componentType);
		}
	}

	// textures
	for (unsigned long long i = 0; i < data->texturesCount; ++i) {
		PTR_FIX(data->textures[i].image, data->images, data->imagesCount);
		PTR_FIX(data->textures[i].sampler, data->imageSamplers, data->imageSamplersCount);
	}

	// images
	for (unsigned long long i = 0; i < data->imagesCount; ++i) {
		PTR_FIX(data->images[i].bufferView, data->bufferViews, data->bufferViewsCount);
	}

	// materials
	for (unsigned long long i = 0; i < data->materialsCount; ++i) {
		PTR_FIX(data->materials[i].normalTexture.texture, data->textures, data->texturesCount);
		PTR_FIX(data->materials[i].emissiveTexture.texture, data->textures, data->texturesCount);
		PTR_FIX(data->materials[i].occlusionTexture.texture, data->textures, data->texturesCount);

		PTR_FIX(data->materials[i].PBRmetallicRoughness.baseColorTexture.texture, data->textures, data->texturesCount);
		PTR_FIX(data->materials[i].PBRmetallicRoughness.metallicRoughnessTexture.texture, data->textures, data->texturesCount);
	}

	// buffer views
	for (unsigned long long i = 0; i < data->bufferViewsCount; ++i) {
		PTR_FIX_REQUIRED(data->bufferViews[i].buffer, data->buffers, data->buffersCount);
	}

	// skins
	for (unsigned long long i = 0; i < data->skinsCount; ++i) {
		for (unsigned long long j = 0; j < data->skins[i].jointsCount; ++j) {
			PTR_FIX_REQUIRED(data->skins[i].joints[j], data->nodes, data->nodesCount);
		}

		PTR_FIX(data->skins[i].skeleton, data->nodes, data->nodesCount);
		PTR_FIX(data->skins[i].inverseBindMatrices, data->accessors, data->accessorsCount);
	}

	// nodes
	for (unsigned long long i = 0; i < data->nodesCount; ++i) {
		for (unsigned long long j = 0; j < data->nodes[i].childrenCount; ++j) {
			PTR_FIX_REQUIRED(data->nodes[i].children[j], data->nodes, data->nodesCount);

			if (data->nodes[i].children[j]->parent) {
				return -1;
			}

			data->nodes[i].children[j]->parent = &data->nodes[i];
		}

		PTR_FIX(data->nodes[i].mesh, data->meshes, data->meshesCount);
		PTR_FIX(data->nodes[i].skin, data->skins, data->skinsCount);
		PTR_FIX(data->nodes[i].camera, data->cameras, data->camerasCount);
	}

	// scenes
	for (unsigned long long i = 0; i < data->scenesCount; ++i) {
		for (unsigned long long j = 0; j < data->scenes[i].nodesCount; ++j) {
			PTR_FIX_REQUIRED(data->scenes[i].nodes[j], data->nodes, data->nodesCount);

			if (data->scenes[i].nodes[j]->parent) {
				return -1;
			}
		}
	}
	PTR_FIX(data->scene, data->scenes, data->scenesCount);

	// animations
	for (unsigned long long i = 0; i < data->animationsCount; ++i) {
		for (unsigned long long j = 0; j < data->animations[i].samplersCount; ++j) {
			PTR_FIX_REQUIRED(data->animations[i].samplers[j].input, data->accessors, data->accessorsCount);
			PTR_FIX_REQUIRED(data->animations[i].samplers[j].output, data->accessors, data->accessorsCount);
		}

		for (unsigned long long j = 0; j < data->animations[i].channelsCount; ++j) {
			PTR_FIX_REQUIRED(data->animations[i].channels[j].sampler, data->animations[i].samplers, data->animations[i].samplersCount);
			PTR_FIX(data->animations[i].channels[j].targetNode, data->nodes, data->nodesCount);
		}
	}

	return 1;
}

static int internal_parse_jsonroot(const char* data, const jsmntok_t* tokens, int tkindex, GLTF2* outData) {
	GLTF_CHECK(tokens[tkindex].type == JSMN_OBJECT, "The expected unprocessed extension is not a json valid object");
	int size = tokens[tkindex].size;
	++tkindex;

	for (int j = 0; j < size; ++j) {
		GLTF_CHECK(tokens[tkindex].type == JSMN_STRING || tokens[tkindex].size != 0, "The expected json data is not a string");

		if (json_strncmp(data, tokens + tkindex, "accessors") == 0) {
			tkindex = internal_parse_accessors(data, tokens, tkindex + 1, outData);
		}
		else if(json_strncmp(data, tokens + tkindex, "animations") == 0) {
			tkindex = internal_parse_animations(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "asset") == 0) {
			tkindex = internal_parse_asset(data, tokens, tkindex + 1, &outData->asset);
		}
		else if (json_strncmp(data, tokens + tkindex, "bufferViews") == 0) {
			tkindex = internal_parse_bufferviews(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "buffers") == 0) {
			tkindex = internal_parse_buffers(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "cameras") == 0) {
			tkindex = internal_parse_cameras(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "images") == 0) {
			tkindex = internal_parse_images(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "materials") == 0) {
			tkindex = internal_parse_materials(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "meshes") == 0) {
			tkindex = internal_parse_meshes(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "nodes") == 0) {
			tkindex = internal_parse_nodes(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "samplers") == 0) {
			tkindex = internal_parse_image_samplers(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "scenes") == 0){
			tkindex = internal_parse_scenes(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "scene") == 0) {
			++tkindex;
			outData->scene = PTR_TO_INDEX(GLTF_Scene, json_to_int(data, tokens + tkindex));
			++tkindex;
		}
		else if (json_strncmp(data, tokens + tkindex, "skins") == 0) {
			tkindex = internal_parse_skins(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "textures") == 0) {
			tkindex = internal_parse_textures(data, tokens, tkindex + 1, outData);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensions") == 0) {
			tkindex = internal_parse_unprocessed_extensions(data, tokens, tkindex, &outData->extensionsCount, &outData->extensions); // fixed: tkindex + 1
		}
		else if (json_strncmp(data, tokens + tkindex, "extensionsUsed") == 0){
			tkindex = json_parse_array_string(data, tokens, tkindex + 1, &outData->extensionsUsed, &outData->extensionsUsedCount);
		}
		else if (json_strncmp(data, tokens + tkindex, "extensionsRequired") == 0) {
			tkindex = json_parse_array_string(data, tokens, tkindex + 1, &outData->extensionsRequired, &outData->extensionsRequiredCount);
		}
		else if (json_strncmp(data, tokens + tkindex, "extras") == 0) {
			tkindex = internal_parse_extras(data, tokens, tkindex + 1, &outData->extras);
		}
		else {
			tkindex = json_parse_skip(tokens, tkindex + 1);
		}

		if (tkindex < 0) return tkindex;
	}
	return tkindex;
}

static int internal_parse_json(const char* data, unsigned long long size, GLTF2* outData) {
	jsmn_parser parser = { 0, 0, 0 };

	if (outData->fileInfo.jsonTkCount == 0) { // get token count
		int tkCount = jsmn_parse(&parser, data, size, NULL, 0);
		if (tkCount <= 0) return -1;
		outData->fileInfo.jsonTkCount = tkCount;
	}

	// allocate memory for the parsing
	jsmntok_t* tokens = (jsmntok_t*)m_malloc(sizeof(jsmntok_t) * (outData->fileInfo.jsonTkCount + 1));
	GLTF_CHECK(tokens != NULL, "Failed to allocate memory for JSON tokens");
	memset(tokens, 0, sizeof(jsmntok_t) * (outData->fileInfo.jsonTkCount + 1));

	// parse
	jsmn_init(&parser);
	int tokenCount = jsmn_parse(&parser, data, size, tokens, outData->fileInfo.jsonTkCount);
	if (tokenCount <= 0) {
		m_free(tokens);
		return -1;
	}

	tokens[tokenCount].type = JSMN_UNDEFINED;

	// begins the parsing at the root-level
	int i = internal_parse_jsonroot(data, tokens, 0, outData);
	m_free(tokens);

	GLTF_CHECK(i >= 0, "Failed to parse JSON root");

	if (i < 0) return -1;
	if (internal_fix_pointers(outData) < 0) return -1;

	outData->fileInfo.json = NULL; // the file buffer is freed after parsing
	outData->fileInfo.jsonSize = size;

	return 1;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// public

GLTFPARSER_API glTF2Result gltf_parse(const char* path, GLTF2* model) {
    if (!path || !path[0] || !model) {
        internal_log_error("Invalid argument: path or model is NULL/empty");
        return GLTF2_ERR_INVALID_ARG;
    }

    memset(model, 0, sizeof(*model));
    model->fileInfo.path = path; // the caller must keep this string alive

    void* data = NULL;
    unsigned long long size = 0;
    if (!gltf_fileread(path, &size, &data)) {
        internal_log_error("Failed to read file: %s", path);
        return GLTF2_ERR_READ_FILE;
    }

    const unsigned char* ptr = (const unsigned char*)data;
    const char* json = (const char*)data;
    unsigned long long jsonSize = size;

    if (size < 4) {
        internal_log_error("File too small to be valid GLTF/GLB");
        m_free(data);
    	gltf_free(model);
    	return GLTF2_ERR_INVALID_FILE_SIZE;
    }

    model->fileInfo.type = GLTF_FileType_GLTF;

    if (gltf_strncmp_impl((const char*)ptr, "glTF", 4) == 0) {
        model->fileInfo.type = GLTF_FileType_GLB;

        if (size < GLB_HEADER_SIZE + GLB_CHUNK_HEADER_SIZE) {
            internal_log_error("GLB file too small (header incomplete)");
            m_free(data);
    		gltf_free(model);
    		return GLTF2_ERR_INVALID_GLTF_HEADER;
        }

        unsigned int version, totalLength, jsonLength, jsonType;
        memcpy(&version, ptr + 4, 4);
        memcpy(&totalLength, ptr + 8, 4);
        memcpy(&jsonLength, ptr + 12, 4);
        memcpy(&jsonType, ptr + 16, 4);

        if (version != 2) {
            internal_log_error("Unsupported GLB version: %u (expected 2)", version);
            m_free(data);
    		gltf_free(model);
    		return GLTF2_ERR_UNSUPPORTED_GLTF_VERSION;
        }
        if (totalLength != size) {
            internal_log_error("GLB size mismatch (header: %u, actual: %llu)", totalLength, size);
            m_free(data);
    		gltf_free(model);
    		return GLTF2_ERR_INVALID_GLTF_HEADER;
        }

        unsigned long long offset = GLB_HEADER_SIZE + GLB_CHUNK_HEADER_SIZE;
        if (jsonType != JSON_CHUNK_TYPE || jsonLength > size - offset) {
            internal_log_error("Invalid JSON chunk");
            m_free(data);
    		gltf_free(model);
    		return GLTF2_ERR_INVALID_JSON_CHUNK;
        }

        json = (const char*)ptr + offset;
        jsonSize = jsonLength;
        offset += jsonLength;

        // optional BIN chunk
        if (offset < size) {
            if (offset + GLB_CHUNK_HEADER_SIZE > size) {
                internal_log_error("Invalid BIN chunk header (out of bounds)");
                m_free(data);
    			gltf_free(model);
    			return GLTF2_ERR_INVALID_BIN_CHUNK;
            }

            unsigned int binLength, binType;
            memcpy(&binLength, ptr + offset, 4);
            memcpy(&binType, ptr + offset + 4, 4);
            offset += GLB_CHUNK_HEADER_SIZE;

            if (binType == BIN_CHUNK_TYPE) {
                if (binLength > size - offset) {
                    internal_log_error("BIN chunk size overflow");
                    m_free(data);
    				gltf_free(model);
    				return GLTF2_ERR_INVALID_BIN_CHUNK;
                }

                model->fileInfo.bin = m_malloc(binLength);
                if (!model->fileInfo.bin) {
                    internal_log_error("Failed to allocate memory for BIN chunk");
                    m_free(data);
    				gltf_free(model);
    				return GLTF2_ERR_BIN_ALLOC_FAILED;
                }
                memcpy(model->fileInfo.bin, ptr + offset, binLength);
                model->fileInfo.binSize = binLength;
            }
        }
    }

    if (internal_parse_json(json, jsonSize, model) < 0) {
        internal_log_error("JSON parsing failed");
        m_free(data);
    	gltf_free(model);
    	return GLTF2_ERR_JSON_PARSE_FAILED;
    }

    // for both .gltf and .glb, after the JSON and BIN data are ready
    if (internal_load_buffers(model) < 0) {
        internal_log_error("Failed to load buffers");
        m_free(data);
    	gltf_free(model);
    	return GLTF2_ERR_READ_FILE;
    }

    m_free(data);
    return GLTF2_OK;
}

GLTFPARSER_API void gltf_free(GLTF2* data) {
    if (!data) return;

    // asset
    m_free(data->asset.copyright);
    m_free(data->asset.generator);
    m_free(data->asset.version);
    m_free(data->asset.minVersion);
    m_free(data->asset.extras);
    internal_free_extensions(data->asset.extensions, data->asset.extensionsCount);

    // accessors
    for (unsigned long long i = 0; i < data->accessorsCount; i++) {
        GLTF_Accessor* a = &data->accessors[i];
        m_free(a->name);
        m_free(a->extras);
        internal_free_extensions(a->extensions, a->extensionsCount);
    }
    m_free(data->accessors);

    // buffer views (their data points into a buffer, so it isn't freed)
    for (unsigned long long i = 0; i < data->bufferViewsCount; i++) {
        GLTF_BufferView* v = &data->bufferViews[i];
        m_free(v->name);
        m_free(v->extras);
        internal_free_extensions(v->extensions, v->extensionsCount);
    }
    m_free(data->bufferViews);

    // buffers
    for (unsigned long long i = 0; i < data->buffersCount; i++) {
        GLTF_Buffer* b = &data->buffers[i];
        if (b->data != data->fileInfo.bin) m_free(b->data); // bin is freed below
        m_free(b->name);
        m_free(b->URI);
        m_free(b->extras);
        internal_free_extensions(b->extensions, b->extensionsCount);
    }
    m_free(data->buffers);

    // meshes
    for (unsigned long long i = 0; i < data->meshesCount; i++) {
        GLTF_Mesh* mesh = &data->meshes[i];

        for (unsigned long long j = 0; j < mesh->primitivesCount; j++) {
            GLTF_Primitive* p = &mesh->primitives[j];
            internal_free_attributes(p->attributes, p->attributesCount);

            for (unsigned long long k = 0; k < p->targetsCount; k++) {
                internal_free_attributes(p->targets[k].attributes, p->targets[k].attributesCount);
            }
            m_free(p->targets);
            m_free(p->extras);
            internal_free_extensions(p->extensions, p->extensionsCount);
        }
        m_free(mesh->primitives);

        for (unsigned long long j = 0; j < mesh->targetNamesCount; j++) m_free(mesh->targetNames[j]);
        m_free(mesh->targetNames);

        m_free(mesh->name);
        m_free(mesh->weights);
        m_free(mesh->extras);
        internal_free_extensions(mesh->extensions, mesh->extensionsCount);
    }
    m_free(data->meshes);

    // materials
    for (unsigned long long i = 0; i < data->materialsCount; i++) {
        GLTF_Material* m = &data->materials[i];
        GLTF_TextureView* views[] = {
            &m->PBRmetallicRoughness.baseColorTexture,
            &m->PBRmetallicRoughness.metallicRoughnessTexture,
            &m->normalTexture,
            &m->occlusionTexture,
            &m->emissiveTexture
        };
        for (int j = 0; j < 5; j++) {
            internal_free_extensions(views[j]->extensions, views[j]->extensionsCount);
        }
        m_free(m->name);
        m_free(m->extras);
        internal_free_extensions(m->extensions, m->extensionsCount);
    }
    m_free(data->materials);

    // images
    for (unsigned long long i = 0; i < data->imagesCount; i++) {
        GLTF_Image* img = &data->images[i];
        m_free(img->name);
        m_free(img->URI);
        m_free(img->mime_type);
        m_free(img->extras);
        internal_free_extensions(img->extensions, img->extensionsCount);
    }
    m_free(data->images);

    // textures
    for (unsigned long long i = 0; i < data->texturesCount; i++) {
        GLTF_Texture* t = &data->textures[i];
        m_free(t->name);
        m_free(t->extras);
        internal_free_extensions(t->extensions, t->extensionsCount);
    }
    m_free(data->textures);

    // image samplers
    for (unsigned long long i = 0; i < data->imageSamplersCount; i++) {
        GLTF_ImageSampler* s = &data->imageSamplers[i];
        m_free(s->name);
        m_free(s->extras);
        internal_free_extensions(s->extensions, s->extensionsCount);
    }
    m_free(data->imageSamplers);

    // skins
    for (unsigned long long i = 0; i < data->skinsCount; i++) {
        GLTF_Skin* s = &data->skins[i];
        m_free(s->name);
        m_free(s->joints);
        m_free(s->extras);
        internal_free_extensions(s->extensions, s->extensionsCount);
    }
    m_free(data->skins);

    // cameras
    for (unsigned long long i = 0; i < data->camerasCount; i++) {
        GLTF_Camera* c = &data->cameras[i];
        if (c->type == CameraType_Perspective) m_free(c->data.perspective.extras);
        else m_free(c->data.orthographic.extras);
        m_free(c->name);
        m_free(c->extras);
        internal_free_extensions(c->extensions, c->extensionsCount);
    }
    m_free(data->cameras);

    // nodes
    for (unsigned long long i = 0; i < data->nodesCount; i++) {
        GLTF_Node* n = &data->nodes[i];
        m_free(n->name);
        m_free(n->children);
        m_free(n->weights);
        m_free(n->extras);
        internal_free_extensions(n->extensions, n->extensionsCount);
    }
    m_free(data->nodes);

    // scenes
    for (unsigned long long i = 0; i < data->scenesCount; i++) {
        GLTF_Scene* s = &data->scenes[i];
        m_free(s->name);
        m_free(s->nodes);
        m_free(s->extras);
        internal_free_extensions(s->extensions, s->extensionsCount);
    }
    m_free(data->scenes);

    // animations
    for (unsigned long long i = 0; i < data->animationsCount; i++) {
        GLTF_Animation* a = &data->animations[i];

        for (unsigned long long j = 0; j < a->samplersCount; j++) {
            m_free(a->samplers[j].extras);
            internal_free_extensions(a->samplers[j].extensions, a->samplers[j].extensionsCount);
        }
        m_free(a->samplers);

        for (unsigned long long j = 0; j < a->channelsCount; j++) {
            m_free(a->channels[j].extras);
            internal_free_extensions(a->channels[j].extensions, a->channels[j].extensionsCount);
        }
        m_free(a->channels);

        m_free(a->name);
        m_free(a->extras);
        internal_free_extensions(a->extensions, a->extensionsCount);
    }
    m_free(data->animations);

    // root
    m_free(data->extras);
    internal_free_extensions(data->extensions, data->extensionsCount);

    for (unsigned long long i = 0; i < data->extensionsUsedCount; i++) m_free(data->extensionsUsed[i]);
    m_free(data->extensionsUsed);

    for (unsigned long long i = 0; i < data->extensionsRequiredCount; i++) m_free(data->extensionsRequired[i]);
    m_free(data->extensionsRequired);

    if (data->fileInfo.type == GLTF_FileType_GLB) m_free(data->fileInfo.bin);

    memset(data, 0, sizeof(*data));
}

GLTFPARSER_API const char *gltf_get_error() {
    return s_gErrors;
}

GLTFPARSER_API void gltf_clear_errors() {
    memset(s_gErrors, 0, GLTF_LOG_BUFFER_SIZE);
}

GLTFPARSER_API const void* gltf_accessor_element(const GLTF_Accessor* acc, unsigned long long i) {
    if (!acc || !acc->bufferView || !acc->bufferView->data || i >= acc->count) return NULL;

    unsigned long long size = internal_calculate_attribute_size(acc->type, acc->componentType);
    unsigned long long viewSize = acc->bufferView->size;

    if (size == 0 || acc->offset > viewSize || size > viewSize - acc->offset) return NULL;
    if (acc->stride && i > (viewSize - acc->offset - size) / acc->stride) return NULL;

    return (const unsigned char*)acc->bufferView->data + acc->offset + i * acc->stride;
}

#ifdef __cplusplus
}
#endif

#endif // GLTFPARSER_IMPLEMENTATION
