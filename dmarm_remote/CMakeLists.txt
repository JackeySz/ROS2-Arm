cmake_minimum_required(VERSION 3.8)
project(dmarm_remote)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(dmarm_msgs REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)

add_executable(task_client src/task_client.cpp)


add_library(task_server SHARED src/task_server.cpp)
target_include_directories(task_server PRIVATE
  ${BUILD_INTERFACE}:${CMAKE_CURRENT_SOURCE_DIR}/include
  ${INSTALL_INTERFACE}:)

target_include_directories(task_client PRIVATE
  ${BUILD_INTERFACE}:${CMAKE_CURRENT_SOURCE_DIR}/include
  ${INSTALL_INTERFACE}:)

target_compile_definitions(task_server
  PRIVATE "TASK_SERVER_CPP_BUILDING_DLL")


ament_target_dependencies(task_server
  "dmarm_msgs"
  "rclcpp"
  "rclcpp_action"
  "rclcpp_components"
  "moveit_ros_planning_interface"
)

ament_target_dependencies(task_client
  "dmarm_msgs"
  "rclcpp"
  "rclcpp_action"
)

rclcpp_components_register_node(task_server
  PLUGIN "dmarm_remote::TaskServer"
  EXECUTABLE task_server_node
)


install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)
install(TARGETS
  task_server
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)
install(TARGETS 
  task_client
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)




if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
