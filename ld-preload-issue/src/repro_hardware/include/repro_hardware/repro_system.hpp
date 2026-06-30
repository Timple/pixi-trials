#ifndef REPRO_HARDWARE__REPRO_SYSTEM_HPP_
#define REPRO_HARDWARE__REPRO_SYSTEM_HPP_

#include <string>
#include <vector>

#include <hardware_interface/hardware_info.hpp>
#include <hardware_interface/system_interface.hpp>
#include <hardware_interface/types/hardware_interface_return_values.hpp>
#include <rclcpp/rclcpp.hpp>

namespace repro_hardware
{

class ReproSystem : public hardware_interface::SystemInterface
{
public:
  hardware_interface::CallbackReturn on_init(
    const hardware_interface::HardwareComponentInterfaceParams & params) override;

  std::vector<hardware_interface::StateInterface> export_state_interfaces() override;

  std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

  hardware_interface::return_type read(
    const rclcpp::Time & time, const rclcpp::Duration & period) override;

  hardware_interface::return_type write(
    const rclcpp::Time & time, const rclcpp::Duration & period) override;

private:
  std::vector<double> position_state_;
  std::vector<double> position_command_;
  rclcpp::Logger logger_{rclcpp::get_logger("ReproSystem")};
};

}  // namespace repro_hardware

#endif  // REPRO_HARDWARE__REPRO_SYSTEM_HPP_
