// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice
#include "remote_ctrl/msg/detail/rover_remote_control__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
remote_ctrl__msg__RoverRemoteControl__init(remote_ctrl__msg__RoverRemoteControl * msg)
{
  if (!msg) {
    return false;
  }
  // motor_speed
  // servo_angle
  return true;
}

void
remote_ctrl__msg__RoverRemoteControl__fini(remote_ctrl__msg__RoverRemoteControl * msg)
{
  if (!msg) {
    return;
  }
  // motor_speed
  // servo_angle
}

bool
remote_ctrl__msg__RoverRemoteControl__are_equal(const remote_ctrl__msg__RoverRemoteControl * lhs, const remote_ctrl__msg__RoverRemoteControl * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // motor_speed
  if (lhs->motor_speed != rhs->motor_speed) {
    return false;
  }
  // servo_angle
  if (lhs->servo_angle != rhs->servo_angle) {
    return false;
  }
  return true;
}

bool
remote_ctrl__msg__RoverRemoteControl__copy(
  const remote_ctrl__msg__RoverRemoteControl * input,
  remote_ctrl__msg__RoverRemoteControl * output)
{
  if (!input || !output) {
    return false;
  }
  // motor_speed
  output->motor_speed = input->motor_speed;
  // servo_angle
  output->servo_angle = input->servo_angle;
  return true;
}

remote_ctrl__msg__RoverRemoteControl *
remote_ctrl__msg__RoverRemoteControl__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  remote_ctrl__msg__RoverRemoteControl * msg = (remote_ctrl__msg__RoverRemoteControl *)allocator.allocate(sizeof(remote_ctrl__msg__RoverRemoteControl), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(remote_ctrl__msg__RoverRemoteControl));
  bool success = remote_ctrl__msg__RoverRemoteControl__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
remote_ctrl__msg__RoverRemoteControl__destroy(remote_ctrl__msg__RoverRemoteControl * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    remote_ctrl__msg__RoverRemoteControl__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
remote_ctrl__msg__RoverRemoteControl__Sequence__init(remote_ctrl__msg__RoverRemoteControl__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  remote_ctrl__msg__RoverRemoteControl * data = NULL;

  if (size) {
    data = (remote_ctrl__msg__RoverRemoteControl *)allocator.zero_allocate(size, sizeof(remote_ctrl__msg__RoverRemoteControl), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = remote_ctrl__msg__RoverRemoteControl__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        remote_ctrl__msg__RoverRemoteControl__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
remote_ctrl__msg__RoverRemoteControl__Sequence__fini(remote_ctrl__msg__RoverRemoteControl__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      remote_ctrl__msg__RoverRemoteControl__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

remote_ctrl__msg__RoverRemoteControl__Sequence *
remote_ctrl__msg__RoverRemoteControl__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  remote_ctrl__msg__RoverRemoteControl__Sequence * array = (remote_ctrl__msg__RoverRemoteControl__Sequence *)allocator.allocate(sizeof(remote_ctrl__msg__RoverRemoteControl__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = remote_ctrl__msg__RoverRemoteControl__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
remote_ctrl__msg__RoverRemoteControl__Sequence__destroy(remote_ctrl__msg__RoverRemoteControl__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    remote_ctrl__msg__RoverRemoteControl__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
remote_ctrl__msg__RoverRemoteControl__Sequence__are_equal(const remote_ctrl__msg__RoverRemoteControl__Sequence * lhs, const remote_ctrl__msg__RoverRemoteControl__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!remote_ctrl__msg__RoverRemoteControl__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
remote_ctrl__msg__RoverRemoteControl__Sequence__copy(
  const remote_ctrl__msg__RoverRemoteControl__Sequence * input,
  remote_ctrl__msg__RoverRemoteControl__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(remote_ctrl__msg__RoverRemoteControl);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    remote_ctrl__msg__RoverRemoteControl * data =
      (remote_ctrl__msg__RoverRemoteControl *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!remote_ctrl__msg__RoverRemoteControl__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          remote_ctrl__msg__RoverRemoteControl__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!remote_ctrl__msg__RoverRemoteControl__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
