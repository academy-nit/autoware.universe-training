#include <chrono>
#include <memory>
#include <sstream>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

#include "autoware_auto_vehicle_msgs/msg/control_mode_report.hpp"
#include "autoware_auto_vehicle_msgs/msg/gear_report.hpp"
#include "autoware_auto_vehicle_msgs/msg/steering_report.hpp"
#include "autoware_auto_vehicle_msgs/msg/velocity_report.hpp"

class DiagnosticsStatusPublisher : public rclcpp::Node
{
public:
  DiagnosticsStatusPublisher()
  : Node("diagnostics_status_publisher")
  {
    using std::placeholders::_1;

    velocity_sub_ = this->create_subscription<autoware_auto_vehicle_msgs::msg::VelocityReport>(
      "/vehicle/status/velocity_status",
      rclcpp::QoS{10},
      std::bind(&DiagnosticsStatusPublisher::onVelocity, this, _1));

    steering_sub_ = this->create_subscription<autoware_auto_vehicle_msgs::msg::SteeringReport>(
      "/vehicle/status/steering_status",
      rclcpp::QoS{10},
      std::bind(&DiagnosticsStatusPublisher::onSteering, this, _1));

    gear_sub_ = this->create_subscription<autoware_auto_vehicle_msgs::msg::GearReport>(
      "/vehicle/status/gear_status",
      rclcpp::QoS{10},
      std::bind(&DiagnosticsStatusPublisher::onGear, this, _1));

    control_mode_sub_ =
      this->create_subscription<autoware_auto_vehicle_msgs::msg::ControlModeReport>(
      "/vehicle/status/control_mode",
      rclcpp::QoS{10},
      std::bind(&DiagnosticsStatusPublisher::onControlMode, this, _1));

    status_pub_ = this->create_publisher<std_msgs::msg::String>(
      "/control/diagnostics_status",
      rclcpp::QoS{10});

    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(500),
      std::bind(&DiagnosticsStatusPublisher::onTimer, this));

    RCLCPP_INFO(this->get_logger(), "Diagnostics status publisher node started.");
  }

private:
  void onVelocity(
    const autoware_auto_vehicle_msgs::msg::VelocityReport::ConstSharedPtr msg)
  {
    latest_speed_mps_ = msg->longitudinal_velocity;
    has_velocity_ = true;
  }

  void onSteering(
    const autoware_auto_vehicle_msgs::msg::SteeringReport::ConstSharedPtr msg)
  {
    latest_steering_rad_ = msg->steering_tire_angle;
    has_steering_ = true;
  }

  void onGear(
    const autoware_auto_vehicle_msgs::msg::GearReport::ConstSharedPtr msg)
  {
    latest_gear_ = msg->report;
    has_gear_ = true;
  }

  void onControlMode(
    const autoware_auto_vehicle_msgs::msg::ControlModeReport::ConstSharedPtr msg)
  {
    latest_control_mode_ = msg->mode;
    has_control_mode_ = true;
  }

  void onTimer()
  {
    std_msgs::msg::String status_msg;
    std::stringstream ss;

    ss << "Diagnostics vehicle status | ";

    if (has_velocity_) {
      ss << "speed=" << latest_speed_mps_ << " m/s, ";
    } else {
      ss << "speed=N/A, ";
    }

    if (has_steering_) {
      ss << "steering=" << latest_steering_rad_ << " rad, ";
    } else {
      ss << "steering=N/A, ";
    }

    if (has_gear_) {
      ss << "gear=" << static_cast<int>(latest_gear_) << ", ";
    } else {
      ss << "gear=N/A, ";
    }

    if (has_control_mode_) {
      ss << "control_mode=" << static_cast<int>(latest_control_mode_);
    } else {
      ss << "control_mode=N/A";
    }

    status_msg.data = ss.str();
    status_pub_->publish(status_msg);
  }

  rclcpp::Subscription<autoware_auto_vehicle_msgs::msg::VelocityReport>::SharedPtr
    velocity_sub_;
  rclcpp::Subscription<autoware_auto_vehicle_msgs::msg::SteeringReport>::SharedPtr
    steering_sub_;
  rclcpp::Subscription<autoware_auto_vehicle_msgs::msg::GearReport>::SharedPtr gear_sub_;
  rclcpp::Subscription<autoware_auto_vehicle_msgs::msg::ControlModeReport>::SharedPtr
    control_mode_sub_;

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr status_pub_;
  rclcpp::TimerBase::SharedPtr timer_;

  double latest_speed_mps_{0.0};
  double latest_steering_rad_{0.0};
  uint8_t latest_gear_{0};
  uint8_t latest_control_mode_{0};

  bool has_velocity_{false};
  bool has_steering_{false};
  bool has_gear_{false};
  bool has_control_mode_{false};
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DiagnosticsStatusPublisher>());
  rclcpp::shutdown();
  return 0;
}
