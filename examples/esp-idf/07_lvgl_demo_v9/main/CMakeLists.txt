idf_component_get_property(LVGL_COMPONENT_DIR lvgl__lvgl COMPONENT_DIR)
set(LV_DEMO_DIR "${LVGL_COMPONENT_DIR}/demos")
file(GLOB_RECURSE LV_DEMOS_SOURCES ${LV_DEMO_DIR}/*.c)
set(EXTRA_REQUIRES)
list(APPEND EXTRA_REQUIRES nvs_flash)

idf_component_register(
    SRCS main.c "../../common/lcd4_lvgl.c" ${LV_DEMOS_SOURCES}
    INCLUDE_DIRS . "../../common" ${LV_DEMO_DIR}
    REQUIRES ${EXTRA_REQUIRES})

idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
target_compile_options(
    ${LVGL_LIB} 
    PRIVATE
        -Wno-error=attributes
        -DLV_LVGL_H_INCLUDE_SIMPLE
        -DLV_USE_DEMO_MUSIC
)
