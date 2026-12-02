#pragma once
#include <functional>
#include <kdl/frames.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <optional>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
#include <std_msgs/msg/string.hpp>

namespace l13_rosbot {

// Does the job of NearestPointNode without tf2: no listener, no
// buffer. The nearest lidar point goes from the frame laser to odom
// with KDL frames, which are multiplied by hand:
//   odom_T_base * base_T_laser * point_in_laser
// base_T_laser comes from the robot's URDF, once. odom_T_base comes
// from the odometry topic, the latest message. KDL does not look at
// time: the odometry message is used as it is, not as it was at the
// stamp of the scan.
class KdlPointNode : public rclcpp::Node {
  public:
    KdlPointNode()
        : rclcpp::Node{"kdl_point_node"},
          // robot_state_publisher publishes the URDF once and keeps
          // it for late subscribers: transient local, depth 1.
          description_subscription_{
              create_subscription<std_msgs::msg::String>(
                  "robot_description",
                  rclcpp::QoS{1}.transient_local().reliable(),
                  std::bind(&KdlPointNode::description_callback, this,
                            std::placeholders::_1))},
          odometry_subscription_{
              create_subscription<nav_msgs::msg::Odometry>(
                  "/odometry/filtered", rclcpp::QoS{10},
                  std::bind(&KdlPointNode::odometry_callback, this,
                            std::placeholders::_1))},
          scan_subscription_{
              create_subscription<sensor_msgs::msg::LaserScan>(
                  "scan", rclcpp::SensorDataQoS{},
                  std::bind(&KdlPointNode::scan_callback, this,
                            std::placeholders::_1))} {}

  private:
    void description_callback(const std_msgs::msg::String &description);
    void odometry_callback(const nav_msgs::msg::Odometry &odometry);
    void scan_callback(const sensor_msgs::msg::LaserScan &scan);
    // Empty until the URDF (or the first odometry message) arrives.
    std::optional<KDL::Frame> base_t_laser_; // laser in base_link
    std::optional<KDL::Frame> odom_t_base_;  // base_link in odom
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr
        description_subscription_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr
        odometry_subscription_;
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr
        scan_subscription_;
};

} // namespace l13_rosbot
