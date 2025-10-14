// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice

#ifndef REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__STRUCT_HPP_
#define REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__remote_ctrl__msg__RoverRemoteControl __attribute__((deprecated))
#else
# define DEPRECATED__remote_ctrl__msg__RoverRemoteControl __declspec(deprecated)
#endif

namespace remote_ctrl
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct RoverRemoteControl_
{
  using Type = RoverRemoteControl_<ContainerAllocator>;

  explicit RoverRemoteControl_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_speed = 0;
      this->servo_angle = 0.0f;
    }
  }

  explicit RoverRemoteControl_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_speed = 0;
      this->servo_angle = 0.0f;
    }
  }

  // field types and members
  using _motor_speed_type =
    int16_t;
  _motor_speed_type motor_speed;
  using _servo_angle_type =
    float;
  _servo_angle_type servo_angle;

  // setters for named parameter idiom
  Type & set__motor_speed(
    const int16_t & _arg)
  {
    this->motor_speed = _arg;
    return *this;
  }
  Type & set__servo_angle(
    const float & _arg)
  {
    this->servo_angle = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator> *;
  using ConstRawPtr =
    const remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__remote_ctrl__msg__RoverRemoteControl
    std::shared_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__remote_ctrl__msg__RoverRemoteControl
    std::shared_ptr<remote_ctrl::msg::RoverRemoteControl_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const RoverRemoteControl_ & other) const
  {
    if (this->motor_speed != other.motor_speed) {
      return false;
    }
    if (this->servo_angle != other.servo_angle) {
      return false;
    }
    return true;
  }
  bool operator!=(const RoverRemoteControl_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct RoverRemoteControl_

// alias to use template instance with default allocator
using RoverRemoteControl =
  remote_ctrl::msg::RoverRemoteControl_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace remote_ctrl

#endif  // REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__STRUCT_HPP_
