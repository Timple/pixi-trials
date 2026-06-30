#include "repro_hardware/repro_system.hpp"

#include <vector>

// Pull in a control_msgs type to make the link dependency realistic (a hardware
// interface commonly references control_msgs). This forces the C++ target to
// link control_msgs::control_msgs, which transitively NEEDs
// libcontrol_msgs__rosidl_generator_py.so.
#include <control_msgs/msg/joint_jog.hpp>

#include <pluginlib/class_list_macros.hpp>

namespace repro_hardware
{

hardware_interface::CallbackReturn ReproSystem::on_init(
  const hardware_interface::HardwareComponentInterfaceParams & params)
{
  if (
    hardware_interface::SystemInterface::on_init(params) !=
    hardware_interface::CallbackReturn::SUCCESS) {
    return hardware_interface::CallbackReturn::ERROR;
  }

  // Touch a control_msgs symbol so the dependency is not optimised away.
  control_msgs::msg::JointJog jog;
  (void)jog;

  position_state_.assign(get_hardware_info().joints.size(), 0.0);
  position_command_.assign(get_hardware_info().joints.size(), 0.0);
  return hardware_interface::CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface> ReproSystem::export_state_interfaces()
{
  std::vector<hardware_interface::StateInterface> state_interfaces;
  const auto & info = get_hardware_info();
  for (std::size_t i = 0; i < info.joints.size(); ++i) {
    state_interfaces.emplace_back(
      info.joints[i].name, hardware_interface::HW_IF_POSITION, &position_state_[i]);
  }
  return state_interfaces;
}

std::vector<hardware_interface::CommandInterface> ReproSystem::export_command_interfaces()
{
  std::vector<hardware_interface::CommandInterface> command_interfaces;
  const auto & info = get_hardware_info();
  for (std::size_t i = 0; i < info.joints.size(); ++i) {
    command_interfaces.emplace_back(
      info.joints[i].name, hardware_interface::HW_IF_POSITION, &position_command_[i]);
  }
  return command_interfaces;
}

hardware_interface::return_type ReproSystem::read(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  position_state_ = position_command_;
  return hardware_interface::return_type::OK;
}

hardware_interface::return_type ReproSystem::write(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  return hardware_interface::return_type::OK;
}

}  // namespace repro_hardware

PLUGINLIB_EXPORT_CLASS(repro_hardware::ReproSystem, hardware_interface::SystemInterface)
