# Get the current folder name
string(REGEX REPLACE ".*/\(.*\)" "\\1" CUR_DIR ${CMAKE_CURRENT_SOURCE_DIR})

# Get namespace
get_namespace(CUR_SUPERIOR_NAMESPACE)
string(REPLACE "::" "_" CUR_SUPERIOR_NAMESPACE_UNDERLINE ${CUR_SUPERIOR_NAMESPACE})

# Set target name
set(CUR_TARGET_NAME ${CUR_SUPERIOR_NAMESPACE_UNDERLINE}_${CUR_DIR})
set(CUR_TARGET_ALIAS_NAME ${CUR_SUPERIOR_NAMESPACE}::${CUR_DIR})

# Tạo shared library chứa tất cả module của pkg này
# AimRT runtime sẽ load .so này khi khởi động
add_library(${CUR_TARGET_NAME} SHARED)
add_library(${CUR_TARGET_ALIAS_NAME} ALIAS ${CUR_TARGET_NAME})

# pkg1.cc: đăng ký các module vào AimRT runtime
target_sources(${CUR_TARGET_NAME} PRIVATE pkg1.cc)

# Link tới các module
target_link_libraries(
  ${CUR_TARGET_NAME}
  PRIVATE hello_world_aimrt::publisher_module
          hello_world_aimrt::subscriber_module
  PUBLIC  aimrt::interface::aimrt_pkg_c_interface)

# Install shared library
install(
  TARGETS ${CUR_TARGET_NAME}
  LIBRARY DESTINATION bin/lib)