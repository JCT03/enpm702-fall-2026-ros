#include "l13_rosbot/dock_frame_node.hpp"

#include <geometry_msgs/msg/transform_stamped.hpp>
#include <numbers>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

namespace l13_rosbot {

namespace {
// The dock's pose in odom, chosen for this example: 2 m ahead of the
// robot's start, 2 m to its right, facing north (a 90 degree turn
// to the left).
constexpr double dock_x_m{2.0};
constexpr double dock_y_m{-2.0};
constexpr double dock_yaw_rad{std::numbers::pi / 2.0};
} // namespace

void DockFrameNode::broadcast_dock_frame() {
    geometry_msgs::msg::TransformStamped transform{};
    transform.header.stamp = now();
    transform.header.frame_id = "odom"; // the parent
    transform.child_frame_id = "dock";  // the child
    transform.transform.translation.x = dock_x_m;
    transform.transform.translation.y = dock_y_m;
    tf2::Quaternion rotation{};
    rotation.setRPY(0.0, 0.0, dock_yaw_rad); // roll, pitch, yaw
    transform.transform.rotation = tf2::toMsg(rotation);
    static_broadcaster_.sendTransform(transform);
    RCLCPP_INFO_STREAM(get_logger(),
                       "static frame "
                           << transform.child_frame_id << " in "
                           << transform.header.frame_id << ": x "
                           << dock_x_m << " m, y " << dock_y_m
                           << " m, yaw " << dock_yaw_rad << " rad");
}

} // namespace l13_rosbot
