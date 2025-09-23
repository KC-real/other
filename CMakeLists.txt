cmake_minimum_required(VERSION 3.15)

project(KCXRMod)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include Paths
set(PUBLIC_INCLUDE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/BNM-Android/include
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/BNM-Android/external/include
)

set(INCLUDE_DIRS
        ${PUBLIC_INCLUDE_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/BNM-Android/external
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/BNM-Android/external/utf8
        ${CMAKE_CURRENT_SOURCE_DIR}/extern/BNM-Android/src/private
)

# Add BNM static lib
add_library(BNM STATIC
        extern/BNM-Android/src/Class.cpp
        extern/BNM-Android/src/ClassesManagement.cpp
        extern/BNM-Android/src/Coroutine.cpp
        extern/BNM-Android/src/Defaults.cpp
        extern/BNM-Android/src/Delegates.cpp
        extern/BNM-Android/src/EventBase.cpp
        extern/BNM-Android/src/Exceptions.cpp
        extern/BNM-Android/src/FieldBase.cpp
        extern/BNM-Android/src/Hooks.cpp
        extern/BNM-Android/src/Image.cpp
        extern/BNM-Android/src/Internals.cpp
        extern/BNM-Android/src/Loading.cpp
        extern/BNM-Android/src/MethodBase.cpp
        extern/BNM-Android/src/MonoStructures.cpp
        extern/BNM-Android/src/PropertyBase.cpp
        extern/BNM-Android/src/UnityStructures.cpp
        extern/BNM-Android/src/Utils.cpp
)

target_include_directories(BNM PUBLIC ${INCLUDE_DIRS})

# Your .so target
add_library(${PROJECT_NAME} SHARED
        native-lib.cpp
        include/XRInput.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC ${PUBLIC_INCLUDE_DIRS} include)

target_link_libraries(${PROJECT_NAME} android log BNM)
