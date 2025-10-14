#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/point32.hpp" // Geändert auf Point32
 
using std::placeholders::_1;

class JoyToRoverNode : public rclcpp::Node
{
public:
    JoyToRoverNode()
    : Node("joy_to_rover_node")
    {
        // Erstellt einen Publisher für das '/rover_remote_com'-Topic mit dem neuen Nachrichtentyp
        publisher_ = this->create_publisher<geometry_msgs::msg::Point32>("rover_remote_com", 10);

        // Erstellt einen Subscriber für das '/joy'-Topic
        subscription_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "joy", 10, std::bind(&JoyToRoverNode::joy_callback, this, _1));

        RCLCPP_INFO(this->get_logger(), "Joy-to-Rover-Node (C++) gestartet. Warte auf Joystick-Daten...");
    }

private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg) const
    {
        // Überprüfen, ob die Achsen-Daten vorhanden sind.
        // Achse 2 ist Index 1, Achse 4 ist Index 3. Wir brauchen also mindestens 4 Achsen.
        if (msg->axes.size() < 4)
        {
            RCLCPP_WARN(this->get_logger(), "Joystick-Nachricht hat weniger als 4 Achsen. Ignoriere.");
            return;
        }

        // Achse 2 (Index 1, linker Stick vertikal) auf Motor-Geschwindigkeit mappen
        // Joy-Werte sind von 1.0 (vorne) bis -1.0 (hinten)
        // Wir mappen dies auf 100% bis -100%
        float motor_speed = msg->axes[1] * 100.0f;

        // Achse 4 (Index 3, rechter Stick horizontal) auf Servo-Winkel mappen
        // Joy-Werte sind von 1.0 (links) bis -1.0 (rechts)
        // Wir mappen dies auf 40° bis -40°
        // Hinweis: Je nach Joystick muss die Achse evtl. invertiert werden (* -1)
        float servo_angle = msg->axes[3] * 40.0f;

        // Erstellen und Füllen der benutzerdefinierten Nachricht
        auto rover_control_msg = geometry_msgs::msg::Point32();
        rover_control_msg.x = motor_speed; // motor_speed in x
        rover_control_msg.y = servo_angle; // servo_angle in y
        rover_control_msg.z = 0.0;         // z bleibt leer

        // Veröffentlichen der Nachricht
        publisher_->publish(rover_control_msg);

        // Optional: Logging der gesendeten Werte
        RCLCPP_DEBUG(this->get_logger(), "Sende: Motor (x)=%.2f, Servo (y)=%.2f", 
                     rover_control_msg.x, rover_control_msg.y);
    }

    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscription_;
    rclcpp::Publisher<geometry_msgs::msg::Point32>::SharedPtr publisher_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<JoyToRoverNode>());
    rclcpp::shutdown();
    return 0;
}
