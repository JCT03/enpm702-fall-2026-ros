from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    ld = LaunchDescription()
    # Every node uses Gazebo's clock, like the rest of the simulation.
    sim_time = {"use_sim_time": True}
    for executable in ["dock_frame_exe", "pan_frame_exe",
                       "dock_listener_exe", "nearest_point_exe"]:
        ld.add_action(Node(
            package="l13_rosbot",
            executable=executable,
            parameters=[sim_time],
            output="screen",
        ))
    return ld
