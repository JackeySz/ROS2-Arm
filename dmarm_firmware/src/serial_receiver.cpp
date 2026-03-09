#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <libserial/SerialPort.h>

#include <chrono>

using namespace std::chrono_literals;

class SerialReceiver : public rclcpp::Node
{
public:

    SerialReceiver() : Node("serial_receiver")
    {
        declare_parameter<std::string>("port", "/dev/ttyACM0");
        std::string port_ = get_parameter("port").as_string();

        publisher_ = create_publisher<std_msgs::msg::String>("serial_receiver", 10);
        timer_ = create_wall_timer(0.01s, std::bind(&SerialReceiver::timerCallback, this));

        stm32_.Open(port_);
        stm32_.SetBaudRate(LibSerial::BaudRate::BAUD_115200);
    }

     //析构函数，对象所在的函数调用完毕，系统自动执行析构函数：清理善后
    ~SerialReceiver()
    {
        stm32_.Close();
    }


    void timerCallback()
    {
        auto message = std_msgs::msg::String();
        if(rclcpp::ok() && stm32_.IsDataAvailable())
        {
            stm32_.ReadLine(message.data);                
        }
        publisher_->publish(message);
    }
   
private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    LibSerial::SerialPort stm32_;

};
int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SerialReceiver>();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}


