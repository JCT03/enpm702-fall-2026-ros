#include "l13_rosbot/dock_listener_node.hpp"

#include <geometry_msgs/msg/transform_stamped.hpp>
#include <iomanip>
#include <tf2/exceptions.h>
#include <tf2/time.h>

namespace l13_rosbot {

void DockListenerNode::look_up_dock() {
    geometry_msgs::msg::TransformStamped transform{};
    try {
        transform = buffer_.lookupTransform(
            "base_link",          // target frame
            "dock",               // source frame
            tf2::TimePointZero);  // the latest time both have
    } catch (const tf2::TransformException &error) {
        RCLCPP_WARN_STREAM(get_logger(),
                           "no transform yet: " << error.what());
        return; // try again in 1 s
    }
    RCLCPP_INFO_STREAM(
        get_logger(),
        "dock in base_link: x "
            << std::fixed << std::setprecision(2)
            << transform.transform.translation.x << " m, y "
            << transform.transform.translation.y << " m");
}

} // namespace l13_rosbot
