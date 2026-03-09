#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <libserial/SerialPort.h>  //安装命令：sudo apt install libserial-dev
using std::placeholders:: _1;

class SerialTransimitter : public rclcpp::Node
{
public:
    SerialTransimitter() : Node("serial_transimitter")
    {
        declare_parameter<std::string>("port", "/dev/ttyACM0");
        std::string port_ = get_parameter("port").as_string();

        subscriber_ = this->create_subscription<std_msgs::msg::String> ("serial_transimitter", 10, std::bind(&SerialTransimitter::msgCallback,this, _1));
        
        stm32_.Open(port_);
        stm32_.SetBaudRate(LibSerial::BaudRate::BAUD_115200);
    }
    //析构函数，对象所在的函数调用完毕，系统自动执行析构函数：清理善后
    ~SerialTransimitter()
    {
        stm32_.Close();
    }

    void msgCallback(const std_msgs::msg::String &msg)
    {
        RCLCPP_INFO_STREAM(get_logger(), "Nem message received, publishing on serial port:" << msg.data);
        stm32_.Write(msg.data);
    }
private:
   rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscriber_;
   LibSerial::SerialPort stm32_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc,argv);
    auto node = std::make_shared<SerialTransimitter>();
   
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}