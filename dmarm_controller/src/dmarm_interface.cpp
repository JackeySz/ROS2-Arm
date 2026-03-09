#include "dmarm_controller/dmarm_interface.hpp"
#include <hardware_interface/types/hardware_interface_type_values.hpp>
#include <pluginlib/class_list_macros.hpp>

/*、
    构造函数在对象创建时调用，用于初始化对象
    析构函数在对象销毁时调用，用于清理资源
*/
namespace dmarm_controller
{
DmarmInterface::DmarmInterface()
{

}

DmarmInterface::~DmarmInterface()
{
    if(stm32_.IsOpen())
    {
        try
        {
            stm32_.Close();
        }
        catch(...)
        {
            RCLCPP_FATAL_STREAM(rclcpp::get_logger("DmarmInterface"), "Something went wrong while closing the connect with port " << port_);
        }
        
    }
}

CallbackReturn DmarmInterface::on_init(const hardware_interface::HardwareInfo & hardware_info) 
{
    CallbackReturn result = hardware_interface::SystemInterface::on_init(hardware_info);

    if(result != CallbackReturn::SUCCESS)
    {
        return result;
    }
    
    try
    {
        port_ = info_.hardware_parameters.at("port");
    }
    catch(const std::out_of_range &e)
    {
        RCLCPP_FATAL_STREAM(rclcpp::get_logger("DmarmInterface"), "No Serial Port provided! Aborting");
        return CallbackReturn::FAILURE;
    }
    
    position_commands_.reserve(info_.joints.size());
    position_states_.reserve(info_.joints.size());
    prev_position_commands_.reserve(info_.joints.size());

    return CallbackReturn::SUCCESS;

}

std::vector<hardware_interface::StateInterface>DmarmInterface::export_state_interfaces()
{
    std::vector<hardware_interface::StateInterface> state_interfaces;
    for(size_t i = 0; i < info_.joints.size(); i++)
    {
        state_interfaces.emplace_back(hardware_interface::StateInterface(info_.joints[i].name, 
                                      hardware_interface::HW_IF_POSITION,
                                      &position_states_[i]));
    }

    return state_interfaces;
}

std::vector<hardware_interface::CommandInterface>DmarmInterface::export_command_interfaces()
{
    std::vector<hardware_interface::CommandInterface> command_interfaces;
    for(size_t i = 0; i < info_.joints.size(); i++)
    {
        command_interfaces.emplace_back(hardware_interface::CommandInterface(info_.joints[i].name, 
                                      hardware_interface::HW_IF_POSITION,
                                      &position_commands_[i]));
    }

    return command_interfaces;
}

CallbackReturn DmarmInterface::on_activate(const rclcpp_lifecycle::State & previous_state) 
{
    RCLCPP_INFO(rclcpp::get_logger("DmarmInterface"), "Starting the robot hardware...");
    position_commands_ = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    prev_position_commands_ = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    position_states_ = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

    try
    {
        stm32_.Open(port_);
        stm32_.SetBaudRate(LibSerial::BaudRate::BAUD_115200);
    }
    catch(...)
    {
        RCLCPP_FATAL_STREAM(rclcpp::get_logger("DmarmInterface"), "Something went wrong while interacting with the port" << port_);
        return CallbackReturn::FAILURE;
    }

    RCLCPP_INFO(rclcpp::get_logger("DmarmInterface"), "Hardware started, ready to take commands");
    return CallbackReturn::SUCCESS;

    
}
CallbackReturn DmarmInterface::on_deactivate(const rclcpp_lifecycle::State & previous_state) 
{
    RCLCPP_INFO(rclcpp::get_logger("DmarmInterface"), "Stopping the robot hardware...");
    if(stm32_.IsOpen())
    {
        try
        {
            stm32_.Close();
        }
        catch(...)
        {
            RCLCPP_FATAL_STREAM(rclcpp::get_logger("DmarmInterface"), "Something went wrong while closing the connection with the port" << port_);
            return CallbackReturn::FAILURE;
        }
        
    }

    RCLCPP_INFO(rclcpp::get_logger("DmarmInterface"), "Hardware stopped");
    return CallbackReturn::SUCCESS; 
}

hardware_interface::return_type DmarmInterface::read(const rclcpp::Time & time, const rclcpp::Duration & period)
{
    // position_states_ = 串口发送回来的电机角度数据；
    position_states_ = position_commands_;
    return hardware_interface::return_type::OK;
}

hardware_interface::return_type DmarmInterface:: write(const rclcpp::Time & time, const rclcpp::Duration & period)
{   
    if(position_commands_ == prev_position_commands_)
    {
        return hardware_interface::return_type::OK;
    }
    std::string msg;
    //设置串口协议格式
    try
    {
        stm32_.Write(msg);
    }
    catch(...)
    {
        RCLCPP_FATAL_STREAM(rclcpp::get_logger("DmarmInterface"), "Something went wrong while sending the message" << msg);
        return hardware_interface::return_type::ERROR;
    }
    
    //更新角度数据
    prev_position_commands_ = position_commands_;
    return hardware_interface::return_type::OK;
}
}

PLUGINLIB_EXPORT_CLASS(dmarm_controller::DmarmInterface, hardware_interface::SystemInterface);