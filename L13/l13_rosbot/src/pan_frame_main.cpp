#include <memory>

#include <rclcpp/rclcpp.hpp>

#include "l13_rosbot/pan_frame_node.hpp"

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node{std::make_shared<l13_rosbot::PanFrameNode>()};
    rclcpp::spin(node);
    if (rclcpp::ok()) {
        rclcpp::shutdown();
    }
}
