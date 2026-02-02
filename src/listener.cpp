#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <chrono>
#include <thread>


int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("qos_listener");

  const int depth = node->declare_parameter<int>("depth", 10);
  const bool reliable = node->declare_parameter<bool>("reliable", true);

  rclcpp::QoS qos{rclcpp::KeepLast(depth)};
  if (reliable) {
    qos.reliable();
  } else {
    qos.best_effort();
  }

  auto sub = node->create_subscription<std_msgs::msg::String>(
    "chatter", qos,
    [](std_msgs::msg::String::ConstSharedPtr msg) {
      RCLCPP_INFO(rclcpp::get_logger("qos_listener"), "I heard: '%s'", msg->data.c_str());
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    });

  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

