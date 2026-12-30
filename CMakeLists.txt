# ----------------------------------------------------------------------- global aspects configuration
# cmake version
cmake_minimum_required(VERSION 3.21)

# project declaration
project(evk VERSION 1 LANGUAGES C)

# cmake configuration
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# organize targets into folders
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ----------------------------------------------------------------------- platform and architecture detection
if(WIN32)                       
    set(PLATFORM_NAME "win32")
elseif(UNIX AND NOT APPLE)      
    set(PLATFORM_NAME "linux")
elseif(APPLE)                   
    set(PLATFORM_NAME "macos")
else()                          
    set(PLATFORM_NAME "other")
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8) 
    set(ARCH_NAME "x64")
else()                          
    set(ARCH_NAME "x86")
endif()

# ----------------------------------------------------------------------- output directory configuration
if(NOT DEFINED EVK_OUTPUT_DIR)
    set(EVK_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}" CACHE PATH "Output directory for EVK libraries")
else()
    message(STATUS "EVK output directory set to: ${EVK_OUTPUT_DIR}")
endif()

# create the full output paths
set(PLATFORM_DIR "${PLATFORM_NAME}-${ARCH_NAME}")
set(DYNAMIC_OUTPUT_DIR "${EVK_OUTPUT_DIR}/${PLATFORM_DIR}/dynamic")
set(STATIC_OUTPUT_DIR  "${EVK_OUTPUT_DIR}/${PLATFORM_DIR}/static")
set(INCLUDE_OUTPUT_DIR "${EVK_OUTPUT_DIR}")

# ensure output directories exist
file(MAKE_DIRECTORY ${DYNAMIC_OUTPUT_DIR})
file(MAKE_DIRECTORY ${STATIC_OUTPUT_DIR})
file(MAKE_DIRECTORY ${INCLUDE_OUTPUT_DIR})

# ----------------------------------------------------------------------- project dependencies
find_package(Vulkan)

if(NOT Vulkan_FOUND)
    message(FATAL_ERROR "Vulkan was not found on this system, please check it's SDK installation")
endif()

# ----------------------------------------------------------------------- project options

# project macro options
option(EVK_ENABLE_VALIDATIONS "Enable API and Vulkan log information about info, warnings and errors" ON)

# ----------------------------------------------------------------------- project files

# project .c files
set(SOURCES
    source/memm/memm_core.c
    #
    source/toolbox/toolbox_darray.c
    source/toolbox/toolbox_dhashtable.c
    source/toolbox/toolbox_idgen.c
    source/toolbox/toolbox_memory.c
    source/toolbox/toolbox_util.c
    #
    source/vecmath/vecmath_op_basic.c
    source/vecmath/vecmath_op_mat.c
    source/vecmath/vecmath_op_quat.c
    source/vecmath/vecmath_op_ray.c
    source/vecmath/vecmath_op_util.c
    source/vecmath/vecmath_op_vec.c
    # 
    source/gltfparser/gltfparser_core.c
    source/gltfparser/gltfparser_util.c
    # evk
    source/evk/evk_core.c
    source/evk/evk_vulkan_core.c
    source/evk/evk_vulkan_drawable_2d.c
    source/evk/evk_vulkan_experimental.c
    source/evk/evk_vulkan_renderphase.c
)

# project .h files
set(HEADERS
    # memm
    include/memm/memm_core.h
    include/memm/memm_defines.h
    include/memm/memm.h
    # toolbox
    include/toolbox/toolbox_darray.h
    include/toolbox/toolbox_defines.h
    include/toolbox/toolbox_dhashtable.h
    include/toolbox/toolbox_idgen.h
    include/toolbox/toolbox_memory.h
    include/toolbox/toolbox_types.h
    include/toolbox/toolbox_util.h
    include/toolbox/toolbox.h
    # vecmath
    include/vecmath/vecmath_defines.h
    include/vecmath/vecmath_op_basic.h
    include/vecmath/vecmath_op_mat.h
    include/vecmath/vecmath_op_quat.h
    include/vecmath/vecmath_op_ray.h
    include/vecmath/vecmath_op_util.h
    include/vecmath/vecmath_op_vec.h
    include/vecmath/vecmath_types.h
    include/vecmath/vecmath.h
    #
    include/gltfparser/gltfparser_core.h
    include/gltfparser/gltfparser_defines.h
    include/gltfparser/gltfparser_types.h
    include/gltfparser/gltfparser_util.h
    # evk-shader
    include/evk/shader/billboard_default.h
    include/evk/shader/billboard_picking.h
    include/evk/shader/grid.h
    include/evk/shader/sprite_default.h
    include/evk/shader/sprite_picking.h
    # evk
    include/evk/evk_core.h
    include/evk/evk_defines.h
    include/evk/evk_types.h
    include/evk/evk_vulkan_core.h
    include/evk/evk_vulkan_drawable_2d.h
    include/evk/evk_vulkan_experimental.h
    include/evk/evk_vulkan_renderphase.h
    include/evk/evk.h
)

# project thirdparty files, for compiling ship
set(THIRDPARTY_FILES
    # stb
    thirdparty/stb/license
    thirdparty/stb/stb_image.h
    # volk
    thirdparty/volk/license
    thirdparty/volk/volk.c
    thirdparty/volk/volk.h
    # jsmn
    thirdparty/jsmn/license
    thirdparty/jsmn/jsmn.h
)

# preserve disk directory structure in visual studio filters
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SOURCES} ${HEADERS})

# ----------------------------------------------------------------------- dynamic library (EVK_D)

add_library(EVK_D SHARED ${SOURCES} ${HEADERS})
target_compile_definitions(EVK_D PUBLIC EVK_SHARED MEMM_SHARED TOOLBOX_SHARED VECMATH_SHARED)
target_compile_definitions(EVK_D PRIVATE EVK_EXPORT MEMM_EXPORT TOOLBOX_EXPORT VECMATH_EXPORT)

set_target_properties(EVK_D PROPERTIES 
    OUTPUT_NAME evk 
    VERSION ${PROJECT_VERSION} 
    SOVERSION ${PROJECT_VERSION_MAJOR}
    RUNTIME_OUTPUT_DIRECTORY "${DYNAMIC_OUTPUT_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${DYNAMIC_OUTPUT_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY "${DYNAMIC_OUTPUT_DIR}"
    PDB_OUTPUT_DIRECTORY     "${DYNAMIC_OUTPUT_DIR}"
)

if(EVK_ENABLE_VALIDATIONS)
    target_compile_definitions(EVK_D PRIVATE EVK_ENABLE_VALIDATIONS=1)
endif()

target_include_directories(EVK_D PRIVATE include thirdparty)
target_link_libraries(EVK_D PUBLIC Vulkan::Headers)

# ----------------------------------------------------------------------- static library (EVK_S)

add_library(EVK_S STATIC ${SOURCES} ${HEADERS})
target_compile_definitions(EVK_S PUBLIC EVK_STATIC)

set_target_properties(EVK_S PROPERTIES 
    OUTPUT_NAME evk 
    CLEAN_DIRECT_OUTPUT 1
    ARCHIVE_OUTPUT_DIRECTORY     "${STATIC_OUTPUT_DIR}"
    COMPILE_PDB_OUTPUT_DIRECTORY "${STATIC_OUTPUT_DIR}"
)

if(EVK_ENABLE_VALIDATIONS)
    target_compile_definitions(EVK_S PRIVATE EVK_ENABLE_VALIDATIONS=1)
endif()

target_include_directories(EVK_S PUBLIC include thirdparty)
target_link_libraries(EVK_S PUBLIC Vulkan::Headers)

# ----------------------------------------------------------------------- auto-generate release include's path

# create the include directory
file(MAKE_DIRECTORY ${INCLUDE_OUTPUT_DIR})

# copy headers while preserving directory structure
function(copy_files HEADER_LIST TARGET_DIR)
    foreach(HEADER ${HEADER_LIST})
        get_filename_component(HEADER_DIR ${HEADER} DIRECTORY)
        
        if(HEADER_DIR)
            set(DEST_DIR "${TARGET_DIR}/${HEADER_DIR}")
        else()
            set(DEST_DIR "${TARGET_DIR}")
        endif()
        
        file(MAKE_DIRECTORY ${DEST_DIR})
        
        set(SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/${HEADER}")
        set(DEST_FILE "${TARGET_DIR}/${HEADER}")
        
        add_custom_command(
            TARGET EVK_D EVK_S POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${SOURCE_FILE}" "${DEST_FILE}"
        )
    endforeach()
endfunction()

copy_files("${HEADERS}" "${INCLUDE_OUTPUT_DIR}")
copy_files("${THIRDPARTY_FILES}" "${INCLUDE_OUTPUT_DIR}")