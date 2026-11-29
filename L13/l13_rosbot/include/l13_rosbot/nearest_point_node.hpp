#pragma once
#include <functional>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

namespace l13_rosbot {

// Finds the point of each lidar scan nearest to the lidar, and moves
// it from the lidar's frame to odom with tf2. The scan's frame and
// stamp go into the point, so tf2 uses the robot's pose at the time
// of the scan.
class NearestPointNode : public rclcpp::Node {
  public:
    NearestPointNode()
        : rclcpp::Node{"nearest_point_node"}, buffer_{get_clock()},
          listener_{buffer_},
          scan_subscription_{
              create_subscription<sensor_msgs::msg::LaserScan>(
                  "scan", rclcpp::SensorDataQoS{},
                  std::bind(&NearestPointNode::scan_callback, this,
                            std::placeholders::_1))} {}

  private:
    void scan_callback(const sensor_msgs::msg::LaserScan &scan);
    tf2_ros::Buffer buffer_;              // keeps the transforms
    tf2_ros::TransformListener listener_; // fills the buffer
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr
        scan_subscription_;
};

} // namespace l13_rosbot
