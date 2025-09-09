cmake_minimum_required(VERSION 3.10)
project(PlaneWar)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
if(MSVC)
    # Windows (Visual Studio)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W3")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2")
else()
    # Linux/Mac (GCC/Clang)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2")
endif()

# Find SFML - handle different installation methods
if(WIN32)
    # On Windows, SFML might be in a custom location
    set(SFML_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/SFML-2.6.1/lib/cmake/SFML" CACHE PATH "SFML directory")
    # Add SFML include directory explicitly
    include_directories("${CMAKE_CURRENT_SOURCE_DIR}/dependencies/SFML-2.6.1/include")
endif()

find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

# Set source files
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Bullet.cpp
    src/Explosion.cpp
    src/SoundManager.cpp
    src/Menu.cpp
    src/Particle.cpp
    src/PowerUp.cpp
    src/CollisionHandler.cpp
    src/SupportPlane.cpp
)

# Create executable
add_executable(plane_war WIN32 ${SOURCES})

# Include directories
target_include_directories(plane_war PRIVATE src)

# Link SFML libraries
if(WIN32)
    # On Windows, link SFML statically or dynamically
    target_link_libraries(plane_war 
        sfml-graphics
        sfml-window
        sfml-system
        sfml-audio
    )
    
    # Copy SFML DLLs to output directory on Windows (for dynamic linking)
    if(NOT SFML_STATIC_LIBRARIES)
        add_custom_command(TARGET plane_war POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:sfml-graphics>
                $<TARGET_FILE:sfml-window>
                $<TARGET_FILE:sfml-system>
                $<TARGET_FILE:sfml-audio>
                $<TARGET_FILE_DIR:plane_war>
        )
    endif()
else()
    target_link_libraries(plane_war sfml-graphics sfml-window sfml-system sfml-audio)
endif()

# Copy assets to build directory
add_custom_command(TARGET plane_war POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:plane_war>/assets)

# Copy picture directory to build directory (if it exists)
if(EXISTS ${CMAKE_SOURCE_DIR}/picture)
    add_custom_command(TARGET plane_war POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/picture $<TARGET_FILE_DIR:plane_war>/picture)
endif()

# Set output directory
set_target_properties(plane_war PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/bin/Debug"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin/Release"
)