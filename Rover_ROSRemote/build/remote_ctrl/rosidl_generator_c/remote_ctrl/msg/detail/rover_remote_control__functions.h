// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice

#ifndef REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__FUNCTIONS_H_
#define REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "remote_ctrl/msg/rosidl_generator_c__visibility_control.h"

#include "remote_ctrl/msg/detail/rover_remote_control__struct.h"

/// Initialize msg/RoverRemoteControl message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * remote_ctrl__msg__RoverRemoteControl
 * )) before or use
 * remote_ctrl__msg__RoverRemoteControl__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
bool
remote_ctrl__msg__RoverRemoteControl__init(remote_ctrl__msg__RoverRemoteControl * msg);

/// Finalize msg/RoverRemoteControl message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
void
remote_ctrl__msg__RoverRemoteControl__fini(remote_ctrl__msg__RoverRemoteControl * msg);

/// Create msg/RoverRemoteControl message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * remote_ctrl__msg__RoverRemoteControl__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
remote_ctrl__msg__RoverRemoteControl *
remote_ctrl__msg__RoverRemoteControl__create();

/// Destroy msg/RoverRemoteControl message.
/**
 * It calls
 * remote_ctrl__msg__RoverRemoteControl__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
void
remote_ctrl__msg__RoverRemoteControl__destroy(remote_ctrl__msg__RoverRemoteControl * msg);

/// Check for msg/RoverRemoteControl message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
bool
remote_ctrl__msg__RoverRemoteControl__are_equal(const remote_ctrl__msg__RoverRemoteControl * lhs, const remote_ctrl__msg__RoverRemoteControl * rhs);

/// Copy a msg/RoverRemoteControl message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
bool
remote_ctrl__msg__RoverRemoteControl__copy(
  const remote_ctrl__msg__RoverRemoteControl * input,
  remote_ctrl__msg__RoverRemoteControl * output);

/// Initialize array of msg/RoverRemoteControl messages.
/**
 * It allocates the memory for the number of elements and calls
 * remote_ctrl__msg__RoverRemoteControl__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
bool
remote_ctrl__msg__RoverRemoteControl__Sequence__init(remote_ctrl__msg__RoverRemoteControl__Sequence * array, size_t size);

/// Finalize array of msg/RoverRemoteControl messages.
/**
 * It calls
 * remote_ctrl__msg__RoverRemoteControl__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
void
remote_ctrl__msg__RoverRemoteControl__Sequence__fini(remote_ctrl__msg__RoverRemoteControl__Sequence * array);

/// Create array of msg/RoverRemoteControl messages.
/**
 * It allocates the memory for the array and calls
 * remote_ctrl__msg__RoverRemoteControl__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
remote_ctrl__msg__RoverRemoteControl__Sequence *
remote_ctrl__msg__RoverRemoteControl__Sequence__create(size_t size);

/// Destroy array of msg/RoverRemoteControl messages.
/**
 * It calls
 * remote_ctrl__msg__RoverRemoteControl__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
void
remote_ctrl__msg__RoverRemoteControl__Sequence__destroy(remote_ctrl__msg__RoverRemoteControl__Sequence * array);

/// Check for msg/RoverRemoteControl message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
bool
remote_ctrl__msg__RoverRemoteControl__Sequence__are_equal(const remote_ctrl__msg__RoverRemoteControl__Sequence * lhs, const remote_ctrl__msg__RoverRemoteControl__Sequence * rhs);

/// Copy an array of msg/RoverRemoteControl messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_remote_ctrl
bool
remote_ctrl__msg__RoverRemoteControl__Sequence__copy(
  const remote_ctrl__msg__RoverRemoteControl__Sequence * input,
  remote_ctrl__msg__RoverRemoteControl__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // REMOTE_CTRL__MSG__DETAIL__ROVER_REMOTE_CONTROL__FUNCTIONS_H_
