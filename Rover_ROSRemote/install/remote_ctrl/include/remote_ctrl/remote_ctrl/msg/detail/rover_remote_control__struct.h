// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice

#ifndef REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__STRUCT_H_
#define REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/RoverRemoteControl in the package remote_ctrl.
typedef struct remote_ctrl__msg__RoverRemoteControl
{
  /// Geschwindigkeit in % (-100 bis 100)
  int16_t motor_speed;
  /// Lenkwinkel in Grad (-40 bis 40)
  float servo_angle;
} remote_ctrl__msg__RoverRemoteControl;

// Struct for a sequence of remote_ctrl__msg__RoverRemoteControl.
typedef struct remote_ctrl__msg__RoverRemoteControl__Sequence
{
  remote_ctrl__msg__RoverRemoteControl * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} remote_ctrl__msg__RoverRemoteControl__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__STRUCT_H_
