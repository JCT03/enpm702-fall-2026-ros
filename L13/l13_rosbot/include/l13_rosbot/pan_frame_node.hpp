#pragma once
#include <chrono>
#include <functional>
#include <rcl_interfaces/msg/set_parameters_result.hpp>
#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <vector>

namespace l13_rosbot {

// Broadcasts one dynamic frame, pan_link: a mount on top of the
// robot that turns left and right. Every 50 ms (20 Hz),
// broadcast_pan_frame computes the mount's angle at the current time
// and sends the transform from base_link to pan_link. The ROSbot has
// no such mount: the frame and its height (height_m_) are chosen for
// this example. The motion comes from two parameters, amplitude_deg
// and period_s; on_parameters_set checks a new value, then stores it,
// so ros2 param set changes the motion while the node runs.
class PanFrameNode : public rclcpp::Node {
  public:
    PanFrameNode()
        : rclcpp::Node{"pan_frame_node"}, broadcaster_{this},
          timer_{create_timer(
              std::chrono::milliseconds{50},
              std::bind(&PanFrameNode::broadcast_pan_frame, this))} {
        declare_motion_parameters(); // amplitude_deg and period_s
    }

  private:
    void broadcast_pan_frame();
    tf2_ros::TransformBroadcaster broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
    double amplitude_rad_{0.0}; // from the parameter amplitude_deg
    double period_s_{0.0};      // from the parameter period_s
    static constexpr double height_m_{0.25};
    // The parameters: declared and read once, then changed by
    // on_parameters_set.
    void declare_motion_parameters();
    rcl_interfaces::msg::SetParametersResult on_parameters_set(
        const std::vector<rclcpp::Parameter> &parameters);
    // Keeps on_parameters_set registered: the callback is removed
    // when the handle is destroyed.
    rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr
        parameter_callback_handle_;
};

} // namespace l13_rosbot
