# The oldest CMake that can build this package.
cmake_minimum_required(VERSION 3.8)
# The package's name: it must match <name> in package.xml.
project(l13_rosbot)

# Compile as standard C++20, as in the C++ part of the course.
# Without these lines, g++ 13 uses its default, gnu++17: C++17 with
# GNU extensions.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON) # stop if the compiler has no C++20
set(CMAKE_CXX_EXTENSIONS OFF) # -std=c++20, not -std=gnu++20

# colcon build passes no build type. Debug adds -g, so breakpoints
# work in a debugger.
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# Turn on the compiler's warnings (GCC or Clang), as in the C++ part
# of the course: -Wall -Wextra: the common warnings; -pedantic-errors:
# code that is not standard C++ is an error; -Wshadow: a variable that
# hides another one, such as a data member.
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -pedantic-errors -Wshadow)
endif()

# find dependencies: one line per package this package uses,
# the same packages as the <depend> lines of package.xml.
find_package(ament_cmake REQUIRED) # this package's build type
# rclcpp: the ROS 2 C++ client library (nodes, publishers, timers)
find_package(rclcpp REQUIRED)
# geometry_msgs: the message types TransformStamped and PointStamped
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED) # the message type LaserScan
find_package(nav_msgs REQUIRED) # the message type Odometry
find_package(std_msgs REQUIRED) # the message type String (the URDF)
# kdl_parser: turns the URDF text into a KDL tree of the robot
find_package(kdl_parser REQUIRED)
# orocos_kdl: KDL's frames, chains and forward kinematics
find_package(orocos_kdl REQUIRED)
find_package(tf2 REQUIRED) # tf2::Quaternion, the tf2 exceptions
# tf2_ros: the broadcasters, the buffer and the listener
find_package(tf2_ros REQUIRED)
# tf2_geometry_msgs: lets tf2 convert and transform geometry_msgs
find_package(tf2_geometry_msgs REQUIRED)

# Lets #include "l13_rosbot/..." find the headers in include/.
include_directories(include)

# Broadcasts the frame dock, which never moves.
add_executable(dock_frame_exe
  src/dock_frame_main.cpp src/dock_frame_node.cpp)
ament_target_dependencies(dock_frame_exe
  rclcpp geometry_msgs tf2 tf2_ros tf2_geometry_msgs)

# Broadcasts the frame pan_link, which turns left and right.
add_executable(pan_frame_exe
  src/pan_frame_main.cpp src/pan_frame_node.cpp)
ament_target_dependencies(pan_frame_exe
  rclcpp geometry_msgs tf2 tf2_ros tf2_geometry_msgs)

# Looks up the frame dock in the frame base_link.
add_executable(dock_listener_exe
  src/dock_listener_main.cpp src/dock_listener_node.cpp)
ament_target_dependencies(dock_listener_exe
  rclcpp geometry_msgs tf2 tf2_ros)

# Moves the nearest lidar point from the frame laser to odom.
add_executable(nearest_point_exe
  src/nearest_point_main.cpp src/nearest_point_node.cpp)
ament_target_dependencies(nearest_point_exe
  rclcpp geometry_msgs sensor_msgs tf2 tf2_ros tf2_geometry_msgs)

# Moves the nearest lidar point from the frame laser to odom with KDL
# frames, without tf2.
add_executable(kdl_point_exe
  src/kdl_point_main.cpp src/kdl_point_node.cpp)
ament_target_dependencies(kdl_point_exe
  rclcpp sensor_msgs nav_msgs std_msgs kdl_parser orocos_kdl)

# Copies the executables to install/l13_rosbot/lib/l13_rosbot, where
# ros2 run and ros2 launch look for them.
install(TARGETS
  dock_frame_exe pan_frame_exe dock_listener_exe nearest_point_exe
  kdl_point_exe
  DESTINATION lib/${PROJECT_NAME})

# Copies the launch folder to install/l13_rosbot/share/l13_rosbot,
# where ros2 launch looks for launch files.
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME})

# Finishes the package (exports it so other packages can find it).
# It must be the last line.
ament_package()
