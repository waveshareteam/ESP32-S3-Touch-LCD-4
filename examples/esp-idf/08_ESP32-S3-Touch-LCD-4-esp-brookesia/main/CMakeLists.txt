idf_component_register(
    SRCS "main.cpp" "../../common/lcd4_lvgl.c"
    INCLUDE_DIRS "." "../../common")

target_compile_options(${COMPONENT_LIB} PUBLIC -Wno-missing-field-initializers)

idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
target_compile_options(${LVGL_LIB} PRIVATE -Wno-error=attributes)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fexceptions")
