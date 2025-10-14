// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "remote_ctrl/msg/detail/rover_remote_control__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace remote_ctrl
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void RoverRemoteControl_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) remote_ctrl::msg::RoverRemoteControl(_init);
}

void RoverRemoteControl_fini_function(void * message_memory)
{
  auto typed_message = static_cast<remote_ctrl::msg::RoverRemoteControl *>(message_memory);
  typed_message->~RoverRemoteControl();
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember RoverRemoteControl_message_member_array[2] = {
  {
    "motor_speed",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(remote_ctrl::msg::RoverRemoteControl, motor_speed),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "servo_angle",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(remote_ctrl::msg::RoverRemoteControl, servo_angle),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers RoverRemoteControl_message_members = {
  "remote_ctrl::msg",  // message namespace
  "RoverRemoteControl",  // message name
  2,  // number of fields
  sizeof(remote_ctrl::msg::RoverRemoteControl),
  RoverRemoteControl_message_member_array,  // message members
  RoverRemoteControl_init_function,  // function to initialize message memory (memory has to be allocated)
  RoverRemoteControl_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t RoverRemoteControl_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &RoverRemoteControl_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace remote_ctrl


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<remote_ctrl::msg::RoverRemoteControl>()
{
  return &::remote_ctrl::msg::rosidl_typesupport_introspection_cpp::RoverRemoteControl_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, remote_ctrl, msg, RoverRemoteControl)() {
  return &::remote_ctrl::msg::rosidl_typesupport_introspection_cpp::RoverRemoteControl_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
