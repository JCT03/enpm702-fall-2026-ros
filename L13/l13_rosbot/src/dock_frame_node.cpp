#include "l13_rosbot/dock_frame_node.hpp"

#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

namespace l13_rosbot {

void DockFrameNode::broadcast_dock_frame() {
    geometry_msgs::msg::TransformStamped transform{};
    transform.header.stamp = now();
    transform.header.frame_id = "odom"; // the parent
    transform.child_frame_id = "dock";  // the child
    transform.transform.translation.x = dock_x_m_;
    transform.transform.translation.y = dock_y_m_;
    tf2::Quaternion rotation{};
    rotation.setRPY(0.0, 0.0, dock_yaw_rad_); // roll, pitch, yaw
    transform.transform.rotation = tf2::toMsg(rotation);
    static_broadcaster_.sendTransform(transform);
    RCLCPP_INFO_STREAM(get_logger(),
                       "static frame "
                           << transform.child_frame_id << " in "
                           << transform.header.frame_id << ": x "
                           << dock_x_m_ << " m, y " << dock_y_m_
                           << " m, yaw " << dock_yaw_rad_ << " rad");
}

} // namespace l13_rosbot
