#pragma once
#include <chrono>
#include <functional>
#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/transform_broadcaster.h>

namespace l13_rosbot {

// Broadcasts one dynamic frame, pan_link: a mount on top of the
// robot that turns left and right. Every 50 ms (20 Hz),
// broadcast_pan_frame computes the mount's angle at the current time
// and sends the transform from base_link to pan_link. The ROSbot has
// no such mount: the frame is chosen for this example.
class PanFrameNode : public rclcpp::Node {
  public:
    PanFrameNode()
        : rclcpp::Node{"pan_frame_node"}, broadcaster_{this},
          timer_{create_timer(
              std::chrono::milliseconds{50},
              std::bind(&PanFrameNode::broadcast_pan_frame, this))} {
    }

  private:
    void broadcast_pan_frame();
    tf2_ros::TransformBroadcaster broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
};

} // namespace l13_rosbot
