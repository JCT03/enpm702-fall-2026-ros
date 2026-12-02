#pragma once
#include <numbers>
#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/static_transform_broadcaster.h>

namespace l13_rosbot {

// Broadcasts one static frame, dock: where a charging dock stands in
// the odom frame, and which way it faces. The dock never moves, so
// the node sends the transform once, in the constructor. The dock's
// pose (dock_x_m_, dock_y_m_, dock_yaw_rad_) is chosen for this example.
class DockFrameNode : public rclcpp::Node {
  public:
    DockFrameNode()
        : rclcpp::Node{"dock_frame_node"}, static_broadcaster_{this} {
        broadcast_dock_frame();
    }

  private:
    void broadcast_dock_frame();
    tf2_ros::StaticTransformBroadcaster static_broadcaster_;
    static constexpr double dock_x_m_{2.0};
    static constexpr double dock_y_m_{-2.0};
    static constexpr double dock_yaw_rad_{std::numbers::pi / 2.0};
};

} // namespace l13_rosbot
