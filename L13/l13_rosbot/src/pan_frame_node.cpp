#include "l13_rosbot/pan_frame_node.hpp"

#include <cmath>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <numbers>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

namespace l13_rosbot {

void PanFrameNode::broadcast_pan_frame() {
    const rclcpp::Time stamp{now()}; // one reading of the clock
    const double cycles{stamp.seconds() / period_s_};
    const double angle_rad{
        amplitude_rad_ * std::sin(2.0 * std::numbers::pi * cycles)};
    geometry_msgs::msg::TransformStamped transform{};
    transform.header.stamp = stamp;
    transform.header.frame_id = "base_link"; // the parent
    transform.child_frame_id = "pan_link";   // the child
    transform.transform.translation.z = height_m_;
    tf2::Quaternion rotation{};
    rotation.setRPY(0.0, 0.0, angle_rad); // roll, pitch, yaw
    transform.transform.rotation = tf2::toMsg(rotation);
    broadcaster_.sendTransform(transform);
}

} // namespace l13_rosbot
