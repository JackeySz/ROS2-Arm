#ifndef DMARM_INTERFACE_H
#define DMARM_INTERFACE_H

#include <rclcpp/rclcpp.hpp>
#include <hardware_interface/system_interface.hpp>
#include <rclcpp_lifecycle/node_interfaces/lifecycle_node_interface.hpp>
#include <rclcpp_lifecycle/state.hpp>
#include <libserial/SerialPort.h>

#include <string>
#include <vector>
namespace dmarm_controller
{

using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

class DmarmInterface : public hardware_interface::SystemInterface
{
public:
    DmarmInterface();
    virtual ~DmarmInterface();

    virtual CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state) override;
    virtual CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state) override;

    virtual CallbackReturn on_init(const hardware_interface::HardwareInfo & hardware_info) override;
    virtual std::vector<hardware_interface::StateInterface>export_state_interfaces() override;
    virtual std::vector<hardware_interface::CommandInterface>export_command_interfaces() override;

    virtual hardware_interface::return_type read(const rclcpp::Time & time, const rclcpp::Duration & period) override;
    virtual hardware_interface::return_type write(const rclcpp::Time & time, const rclcpp::Duration & period) override;

private:
    LibSerial::SerialPort stm32_;
    std::string port_;
    
    std::vector<double> position_commands_;
    std::vector<double> prev_position_commands_;
    std::vector<double> position_states_;

};

class DmarmData
{
public:
    typedef struct 
    {
        uint8_t SOF;
        
    }Dmarm_Command_Data_t;
    
};
}
#endif