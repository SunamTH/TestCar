// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice

#ifndef REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__TRAITS_HPP_
#define REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "remote_ctrl/msg/detail/rover_remote_control__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace remote_ctrl
{

namespace msg
{

inline void to_flow_style_yaml(
  const RoverRemoteControl & msg,
  std::ostream & out)
{
  out << "{";
  // member: motor_speed
  {
    out << "motor_speed: ";
    rosidl_generator_traits::value_to_yaml(msg.motor_speed, out);
    out << ", ";
  }

  // member: servo_angle
  {
    out << "servo_angle: ";
    rosidl_generator_traits::value_to_yaml(msg.servo_angle, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const RoverRemoteControl & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: motor_speed
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "motor_speed: ";
    rosidl_generator_traits::value_to_yaml(msg.motor_speed, out);
    out << "\n";
  }

  // member: servo_angle
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "servo_angle: ";
    rosidl_generator_traits::value_to_yaml(msg.servo_angle, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const RoverRemoteControl & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace remote_ctrl

namespace rosidl_generator_traits
{

[[deprecated("use remote_ctrl::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const remote_ctrl::msg::RoverRemoteControl & msg,
  std::ostream & out, size_t indentation = 0)
{
  remote_ctrl::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use remote_ctrl::msg::to_yaml() instead")]]
inline std::string to_yaml(const remote_ctrl::msg::RoverRemoteControl & msg)
{
  return remote_ctrl::msg::to_yaml(msg);
}

template<>
inline const char * data_type<remote_ctrl::msg::RoverRemoteControl>()
{
  return "remote_ctrl::msg::RoverRemoteControl";
}

template<>
inline const char * name<remote_ctrl::msg::RoverRemoteControl>()
{
  return "remote_ctrl/msg/RoverRemoteControl";
}

template<>
struct has_fixed_size<remote_ctrl::msg::RoverRemoteControl>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<remote_ctrl::msg::RoverRemoteControl>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<remote_ctrl::msg::RoverRemoteControl>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__TRAITS_HPP_
