#pragma once
#include <chrono>
#include <functional>
#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

namespace l13_rosbot {

// Asks tf2 where the dock is, as the robot sees it. Every 1 s,
// look_up_dock looks up the frame dock in the frame base_link and
// logs its position. A missing transform is logged as a warning, and
// the node tries again at the next call.
class DockListenerNode : public rclcpp::Node {
  public:
    DockListenerNode()
        : rclcpp::Node{"dock_listener_node"}, buffer_{get_clock()},
          listener_{buffer_},
          timer_{create_timer(
              std::chrono::seconds{1},
              std::bind(&DockListenerNode::look_up_dock, this))} {}

  private:
    void look_up_dock();
    tf2_ros::Buffer buffer_;              // keeps the transforms
    tf2_ros::TransformListener listener_; // fills the buffer
    rclcpp::TimerBase::SharedPtr timer_;
};

} // namespace l13_rosbot
