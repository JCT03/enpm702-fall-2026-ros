#include "l13_rosbot/pan_frame_node.hpp"

#include <cmath>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <numbers>
#include <string>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

namespace l13_rosbot {

void PanFrameNode::broadcast_pan_frame() {
    const rclcpp::Time stamp{now()}; // one reading of the clock
    const double cycles{stamp.seconds() / period_s_};
    const double angle_rad{
        amplitude_rad_ * std::sin(2.0 * std::numbers::pi * cycles)};
    geometry_msgs::msg::TransformStamped transform{};
    transform.header.stamp = stamp;
    transform.header.frame_id = "base_link"; // the parent
    transform.child_frame_id = "pan_link";   // the child
    transform.transform.translation.z = height_m_;
    tf2::Quaternion rotation{};
    rotation.setRPY(0.0, 0.0, angle_rad); // roll, pitch, yaw
    transform.transform.rotation = tf2::toMsg(rotation);
    broadcaster_.sendTransform(transform);
}

namespace {

// What is wrong with a value of the motion's parameters, or "" when
// it is good. Written so that a NaN value fails too.
std::string motion_problem(const std::string &name, double value) {
    if (name == "amplitude_deg" && !(value >= 0.0 && value <= 90.0)) {
        return "amplitude_deg must be from 0 to 90";
    }
    if (name == "period_s" && !(value > 0.0)) {
        return "period_s must be more than 0";
    }
    return "";
}

} // namespace

void PanFrameNode::declare_motion_parameters() {
    // Declare each parameter with its default value, then read it
    // once, into a data member. A bad value given at start (-p on the
    // command line) is reported, and the default is used instead.
    const double amplitude_deg{declare_parameter("amplitude_deg", 60.0)};
    const double period_s{declare_parameter("period_s", 8.0)};
    const std::string amplitude_problem{
        motion_problem("amplitude_deg", amplitude_deg)};
    const std::string period_problem{motion_problem("period_s", period_s)};
    if (!amplitude_problem.empty()) {
        RCLCPP_ERROR_STREAM(get_logger(), amplitude_problem << ": using 60");
    }
    if (!period_problem.empty()) {
        RCLCPP_ERROR_STREAM(get_logger(), period_problem << ": using 8");
    }
    amplitude_rad_ = (amplitude_problem.empty() ? amplitude_deg : 60.0) *
                     std::numbers::pi / 180.0;
    period_s_ = period_problem.empty() ? period_s : 8.0;
    // Runs each time someone sets one of this node's parameters.
    parameter_callback_handle_ = add_on_set_parameters_callback(
        std::bind(&PanFrameNode::on_parameters_set, this,
                  std::placeholders::_1));
}

rcl_interfaces::msg::SetParametersResult PanFrameNode::on_parameters_set(
    const std::vector<rclcpp::Parameter> &parameters) {
    rcl_interfaces::msg::SetParametersResult result{};
    // First check every new value. One bad value rejects the whole
    // change.
    for (const auto &parameter : parameters) {
        const std::string &name{parameter.get_name()};
        if (name != "amplitude_deg" && name != "period_s") {
            continue;
        }
        const std::string problem{
            motion_problem(name, parameter.as_double())};
        if (!problem.empty()) {
            result.successful = false;
            result.reason = problem;
            return result;
        }
    }
    // Every value is good: store the new ones, so the next
    // broadcast_pan_frame uses them.
    for (const auto &parameter : parameters) {
        const std::string &name{parameter.get_name()};
        if (name == "amplitude_deg") {
            amplitude_rad_ =
                parameter.as_double() * std::numbers::pi / 180.0;
        } else if (name == "period_s") {
            period_s_ = parameter.as_double();
        }
        const std::string value{parameter.value_to_string()};
        RCLCPP_INFO_STREAM(get_logger(),
                           "new value: " << name << " = " << value);
    }
    result.successful = true;
    return result;
}

} // namespace l13_rosbot
