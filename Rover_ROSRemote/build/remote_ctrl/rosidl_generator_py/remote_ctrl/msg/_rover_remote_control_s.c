// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from remote_ctrl:msg/RoverRemoteControl.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "remote_ctrl/msg/detail/rover_remote_control__struct.h"
#include "remote_ctrl/msg/detail/rover_remote_control__functions.h"


ROSIDL_GENERATOR_C_EXPORT
bool remote_ctrl__msg__rover_remote_control__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[57];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("remote_ctrl.msg._rover_remote_control.RoverRemoteControl", full_classname_dest, 56) == 0);
  }
  remote_ctrl__msg__RoverRemoteControl * ros_message = _ros_message;
  {  // motor_speed
    PyObject * field = PyObject_GetAttrString(_pymsg, "motor_speed");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->motor_speed = (int16_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // servo_angle
    PyObject * field = PyObject_GetAttrString(_pymsg, "servo_angle");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->servo_angle = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * remote_ctrl__msg__rover_remote_control__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of RoverRemoteControl */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("remote_ctrl.msg._rover_remote_control");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "RoverRemoteControl");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  remote_ctrl__msg__RoverRemoteControl * ros_message = (remote_ctrl__msg__RoverRemoteControl *)raw_ros_message;
  {  // motor_speed
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->motor_speed);
    {
      int rc = PyObject_SetAttrString(_pymessage, "motor_speed", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // servo_angle
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->servo_angle);
    {
      int rc = PyObject_SetAttrString(_pymessage, "servo_angle", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
