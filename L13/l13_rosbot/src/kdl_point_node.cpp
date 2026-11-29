#include "l13_rosbot/kdl_point_node.hpp"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <kdl/chain.hpp>
#include <kdl/chainfksolverpos_recursive.hpp>
#include <kdl/frames.hpp>
#include <kdl/jntarray.hpp>
#include <kdl/tree.hpp>
#include <kdl_parser/kdl_parser.hpp>
#include <limits>
#include <numbers>

namespace l13_rosbot {

namespace {
// The lidar also sees parts of the robot: returns up to this
// distance, in meters, are skipped. Measured in the simulation.
constexpr double robot_reach_m{0.3};
} // namespace

void KdlPointNode::description_callback(
    const std_msgs::msg::String &description) {
    if (base_t_laser_.has_value()) {
        return; // the URDF does not change: one is enough
    }
    // The URDF text becomes a tree of KDL segments, one per link.
    KDL::Tree tree{};
    if (!kdl_parser::treeFromString(description.data, tree)) {
        RCLCPP_ERROR(get_logger(), "cannot parse the robot_description");
        return;
    }
    // The chain of segments from base_link to laser.
    KDL::Chain chain{};
    if (!tree.getChain("base_link", "laser", chain)) {
        RCLCPP_ERROR(get_logger(), "no chain from base_link to laser");
        return;
    }
    // The solver wants one angle per joint. Every joint on this chain
    // is fixed, so none has an angle: the log line below shows 0
    // joints. KDL::JntArray starts with all angles at zero anyway.
    const KDL::JntArray joints{chain.getNrOfJoints()};
    KDL::ChainFkSolverPos_recursive solver{chain};
    KDL::Frame base_t_laser{};
    if (solver.JntToCart(joints, base_t_laser) < 0) {
        RCLCPP_ERROR(get_logger(), "forward kinematics failed");
        return;
    }
    base_t_laser_ = base_t_laser;
    double roll_rad{0.0};
    double pitch_rad{0.0};
    double yaw_rad{0.0};
    base_t_laser.M.GetRPY(roll_rad, pitch_rad, yaw_rad);
    RCLCPP_INFO_STREAM(
        get_logger(),
        std::fixed
            << std::setprecision(3) << "base_link to laser: joints "
            << chain.getNrOfJoints() << ", position ("
            << base_t_laser.p.x() << ", " << base_t_laser.p.y() << ", "
            << base_t_laser.p.z() << "), yaw " << yaw_rad << " rad ("
            << yaw_rad * 180.0 / std::numbers::pi << " deg)");
}

void KdlPointNode::odometry_callback(
    const nav_msgs::msg::Odometry &odometry) {
    const auto &pose{odometry.pose.pose};
    // The pose of base_link in odom: a rotation and a position.
    odom_t_base_ = KDL::Frame{
        KDL::Rotation::Quaternion(pose.orientation.x, pose.orientation.y,
                                  pose.orientation.z,
                                  pose.orientation.w),
        KDL::Vector{pose.position.x, pose.position.y, pose.position.z}};
}

void KdlPointNode::scan_callback(
    const sensor_msgs::msg::LaserScan &scan) {
    if (!base_t_laser_.has_value() || !odom_t_base_.has_value()) {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 1000,
                             "scan skipped: no URDF chain or no "
                             "odometry yet");
        return;
    }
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
    // The point in the lidar's frame.
    const KDL::Vector in_laser{nearest_m * std::cos(angle_rad),
                               nearest_m * std::sin(angle_rad), 0.0};
    // Frame * Frame chains two moves, Frame * Vector moves a point.
    const KDL::Frame odom_t_laser{*odom_t_base_ * *base_t_laser_};
    const KDL::Vector in_odom{odom_t_laser * in_laser};
    RCLCPP_INFO_STREAM_THROTTLE(
        get_logger(), *get_clock(), 1000,
        std::fixed << std::setprecision(2) << "nearest point: laser ("
                   << in_laser.x() << ", " << in_laser.y() << "), odom ("
                   << in_odom.x() << ", " << in_odom.y() << ")");
}

} // namespace l13_rosbot
