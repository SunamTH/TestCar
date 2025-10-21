#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"
#include <memory>

class ConnectionWDNode : public rclcpp::Node
{
public:
  ConnectionWDNode()
  : Node("connection_wd_micros_node")
  {
    // Deklariert einen Parameter 'value_to_add' mit einem Standardwert von 17.0
    // Dieser Wert kann nun von außen (z.B. über eine Launch-Datei) konfiguriert werden.
    this->declare_parameter<double>("value_to_add", 17.0);
    value_to_add_ = this->get_parameter("value_to_add").as_double();

    // Erstellt einen Publisher für das 'ConnAGCL'-Topic
    publisher_ = this->create_publisher<std_msgs::msg::Float64>("ConnAGCL", 10);    

    // Erstellt einen Subscriber für das 'ConnCLAG'-Topic
    subscription_ = this->create_subscription<std_msgs::msg::Float64>(
      "ConnCLAG", 10, std::bind(&ConnectionWDNode::topic_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "Connection Watchdog Node gestartet. Warte auf Nachrichten auf 'ConnCLAG'...");
  }
  

private:
  void topic_callback(const std_msgs::msg::Float64::SharedPtr msg) const
  {
    RCLCPP_INFO(this->get_logger(), "Empfangen: '%f'", msg->data);

    auto new_msg = std_msgs::msg::Float64();
    new_msg.data = msg->data + value_to_add_;

    RCLCPP_INFO(this->get_logger(), "Sende: '%f'", new_msg.data);
    publisher_->publish(new_msg);
  }

  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscription_;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
  double value_to_add_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ConnectionWDNode>());
  rclcpp::shutdown();
  return 0;
}
