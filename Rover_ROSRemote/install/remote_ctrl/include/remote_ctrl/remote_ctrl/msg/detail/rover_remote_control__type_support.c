// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "remote_ctrl/msg/detail/rover_remote_control__rosidl_typesupport_introspection_c.h"
#include "remote_ctrl/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "remote_ctrl/msg/detail/rover_remote_control__functions.h"
#include "remote_ctrl/msg/detail/rover_remote_control__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  remote_ctrl__msg__RoverRemoteControl__init(message_memory);
}

void remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_fini_function(void * message_memory)
{
  remote_ctrl__msg__RoverRemoteControl__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_member_array[2] = {
  {
    "motor_speed",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(remote_ctrl__msg__RoverRemoteControl, motor_speed),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "servo_angle",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(remote_ctrl__msg__RoverRemoteControl, servo_angle),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_members = {
  "remote_ctrl__msg",  // message namespace
  "RoverRemoteControl",  // message name
  2,  // number of fields
  sizeof(remote_ctrl__msg__RoverRemoteControl),
  remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_member_array,  // message members
  remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_init_function,  // function to initialize message memory (memory has to be allocated)
  remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_type_support_handle = {
  0,
  &remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_remote_ctrl
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, remote_ctrl, msg, RoverRemoteControl)() {
  if (!remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_type_support_handle.typesupport_identifier) {
    remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &remote_ctrl__msg__RoverRemoteControl__rosidl_typesupport_introspection_c__RoverRemoteControl_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
