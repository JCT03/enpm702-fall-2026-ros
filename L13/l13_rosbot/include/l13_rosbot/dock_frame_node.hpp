#pragma once
#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/static_transform_broadcaster.h>

namespace l13_rosbot {

// Broadcasts one static frame, dock: where a charging dock stands in
// the odom frame, and which way it faces. The dock never moves, so
// the node sends the transform once, in the constructor.
class DockFrameNode : public rclcpp::Node {
  public:
    DockFrameNode()
        : rclcpp::Node{"dock_frame_node"}, static_broadcaster_{this} {
        broadcast_dock_frame();
    }

  private:
    void broadcast_dock_frame();
    tf2_ros::StaticTransformBroadcaster static_broadcaster_;
};

} // namespace l13_rosbot
