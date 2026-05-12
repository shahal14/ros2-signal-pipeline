cmake_minimum_required(VERSION 3.8)
project(signal_processors)
set(CMAKE_CXX_STANDARD 17)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

set(SIG_INCLUDE "$ENV{HOME}/ros2_ws/src/signal_processing_lib/include")

add_executable(cpp_processor_node src/cpp_processor_node.cpp)
target_include_directories(cpp_processor_node PRIVATE ${SIG_INCLUDE})
ament_target_dependencies(cpp_processor_node rclcpp std_msgs)
install(TARGETS cpp_processor_node DESTINATION lib/${PROJECT_NAME})

install(PROGRAMS scripts/python_processor_node.py
  DESTINATION lib/${PROJECT_NAME})
ament_package()
