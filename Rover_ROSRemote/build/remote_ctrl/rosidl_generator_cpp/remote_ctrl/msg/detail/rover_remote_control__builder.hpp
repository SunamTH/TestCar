// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice

#ifndef REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__BUILDER_HPP_
#define REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "remote_ctrl/msg/detail/rover_remote_control__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace remote_ctrl
{

namespace msg
{

namespace builder
{

class Init_RoverRemoteControl_servo_angle
{
public:
  explicit Init_RoverRemoteControl_servo_angle(::remote_ctrl::msg::RoverRemoteControl & msg)
  : msg_(msg)
  {}
  ::remote_ctrl::msg::RoverRemoteControl servo_angle(::remote_ctrl::msg::RoverRemoteControl::_servo_angle_type arg)
  {
    msg_.servo_angle = std::move(arg);
    return std::move(msg_);
  }

private:
  ::remote_ctrl::msg::RoverRemoteControl msg_;
};

class Init_RoverRemoteControl_motor_speed
{
public:
  Init_RoverRemoteControl_motor_speed()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RoverRemoteControl_servo_angle motor_speed(::remote_ctrl::msg::RoverRemoteControl::_motor_speed_type arg)
  {
    msg_.motor_speed = std::move(arg);
    return Init_RoverRemoteControl_servo_angle(msg_);
  }

private:
  ::remote_ctrl::msg::RoverRemoteControl msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::remote_ctrl::msg::RoverRemoteControl>()
{
  return remote_ctrl::msg::builder::Init_RoverRemoteControl_motor_speed();
}

}  // namespace remote_ctrl

#endif  // REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__BUILDER_HPP_
