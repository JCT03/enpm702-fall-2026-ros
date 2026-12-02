#include "l13_rosbot/nearest_point_node.hpp"

#include <cmath>
#include <cstddef>
#include <geometry_msgs/msg/point_stamped.hpp>
#include <iomanip>
#include <limits>
#include <tf2/exceptions.h>
#include <tf2/time.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

namespace l13_rosbot {

namespace {
// The lidar also sees parts of the robot: returns up to this
// distance, in meters, are skipped. Measured in the simulation.
constexpr double robot_reach_m{0.3};
} // namespace

void NearestPointNode::scan_callback(
    const sensor_msgs::msg::LaserScan &scan) {
    // The nearest return. A beam that hit nothing is inf: it is not a
    // distance. A return closer than robot_reach_m hit the robot.
    double nearest_m{std::numeric_limits<double>::infinity()};
    double angle_rad{0.0};
    for (std::size_t i{0}; i < scan.ranges.size(); ++i) {
        const double range_m{scan.ranges[i]};
        if (std::isfinite(range_m) && range_m > robot_reach_m &&
            range_m < nearest_m) {
            nearest_m = range_m;
            angle_rad = scan.angle_min +
                        static_cast<double>(i) * scan.angle_increment;
        }
    }
    if (!std::isfinite(nearest_m)) {
        return; // no return in this scan
    }
    // The point in the lidar's frame, at the time of the scan.
    geometry_msgs::msg::PointStamped in_laser{};
    in_laser.header = scan.header; // frame laser, the scan's stamp
    in_laser.point.x = nearest_m * std::cos(angle_rad);
    in_laser.point.y = nearest_m * std::sin(angle_rad);
    try {
        // Wait at most 0.1 s for the robot's pose at that time.
        const auto in_odom{buffer_.transform(
            in_laser, "odom", tf2::durationFromSec(0.1))};
        RCLCPP_INFO_STREAM_THROTTLE(
            get_logger(), *get_clock(), 1000,
            std::fixed << std::setprecision(2) << "nearest point: "
                       << in_laser.header.frame_id << " ("
                       << in_laser.point.x << ", "
                       << in_laser.point.y << "), odom ("
                       << in_odom.point.x << ", " << in_odom.point.y
                       << ")");
    } catch (const tf2::TransformException &error) {
        RCLCPP_WARN_STREAM(get_logger(),
                           "point dropped: " << error.what());
    }
}

} // namespace l13_rosbot
