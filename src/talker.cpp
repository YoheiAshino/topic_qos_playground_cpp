#include <chrono>
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

using namespace std::chrono_literals;

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("qos_talker");

  const int depth = node->declare_parameter<int>("depth", 10);
  const bool reliable = node->declare_parameter<bool>("reliable", true);

  rclcpp::QoS qos{rclcpp::KeepLast(depth)};
  if (reliable) {
    qos.reliable();
  } else {
    qos.best_effort();
  }

  auto pub = node->create_publisher<std_msgs::msg::String>("chatter", qos);

  int count = 0;
  auto timer = node->create_wall_timer(10ms, [&]() {
    std_msgs::msg::String msg;
    msg.data = "hello " + std::to_string(count++);
    pub->publish(msg);
  });

  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

