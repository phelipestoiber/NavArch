add_library(naval_geometry STATIC parametric.cpp)

target_include_directories(naval_geometry PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(naval_geometry PUBLIC 
    naval_core
)
