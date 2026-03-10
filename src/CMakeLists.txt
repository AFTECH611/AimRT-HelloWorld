# Set namespace
set_root_namespace("hello_world_aimrt")

# protocols
add_subdirectory(protocols/hello_proto)

# module
add_subdirectory(module/publisher_module)
add_subdirectory(module/subscriber_module)

# pkg
add_subdirectory(pkg/pkg1)

# install
if(CMAKE_SYSTEM_NAME MATCHES "Linux")
  set(CUR_INSTALL_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/install/linux)
else()
  message(FATAL_ERROR "Unsupport os")
endif()

install(
  DIRECTORY ${CUR_INSTALL_SOURCE_DIR}/bin
  DESTINATION ./
  USE_SOURCE_PERMISSIONS)

# build all
add_custom_target(
  hello_world_aimrt_build_all ALL
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CUR_INSTALL_SOURCE_DIR}/bin ${CMAKE_BINARY_DIR}
  DEPENDS aimrt::runtime::main
          hello_world_aimrt::pkg1)