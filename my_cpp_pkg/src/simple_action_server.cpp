#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include "dmarm_msgs/action/fibonacci.hpp"
#include <rclcpp_components/register_node_macro.hpp>
#include <memory>
#include <thread>

using namespace std::placeholders;

namespace dmarm_cpp_examples
{
class SimpleActionServer : public rclcpp::Node
{

public:
   explicit SimpleActionServer(const rclcpp::NodeOptions& options = rclcpp::NodeOptions()) : Node("simple_action_server", options)
   {
      action_server_ = rclcpp_action::create_server<dmarm_msgs::action::Fibonacci>(
         this, "fibonacci", std::bind(&SimpleActionServer::goalCallback, this, _1, _2),
         std::bind(&SimpleActionServer::cancelCallback, this, _1), 
         std::bind(&SimpleActionServer::acceptedCallback, this, _1));

         RCLCPP_INFO(this->get_logger(), "starting the Action Server");
   }

private:
   rclcpp_action::Server<dmarm_msgs::action::Fibonacci>::SharedPtr action_server_;
   rclcpp_action::GoalResponse goalCallback(const rclcpp_action::GoalUUID& uuid, std::shared_ptr<const dmarm_msgs::action::Fibonacci::Goal> goal)
   {
      RCLCPP_INFO_STREAM(this->get_logger(), "Receive goal request with order: " << goal->order);
      return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
   }

   void acceptedCallback(const std::shared_ptr<rclcpp_action::ServerGoalHandle<dmarm_msgs::action::Fibonacci>> goal_handle)
   {
      std::thread{std::bind(&SimpleActionServer::execute, this, _1), goal_handle}.detach(); //独立线程，客户端保持自由，不会等待服务器执行
   }

   void execute(const std::shared_ptr<rclcpp_action::ServerGoalHandle<dmarm_msgs::action::Fibonacci>> goal_handle) 
   {
      RCLCPP_INFO(this->get_logger(), "Executing goal");
      rclcpp::Rate loop_rate(1); //1s循环

      auto const goal = goal_handle->get_goal();
      //auto feedback = std::shared_ptr<dmarm_msgs::action::Fibonacci::Feedback>(); //创建空指针，未分配对象
      auto feedback = std::make_shared<dmarm_msgs::action::Fibonacci::Feedback>(); //分配并初始化对象，返回有效指针
      auto& sequence = feedback->partial_sequence;

      sequence.push_back(0);
      sequence.push_back(1);

      auto result = std::make_shared<dmarm_msgs::action::Fibonacci::Result>();//分配并初始化对象，返回有效指针

      for(int i = 1; (i < goal->order) && rclcpp::ok(); i++)
      {
         if(goal_handle->is_canceling())
         {
            result->sequence = sequence;
            goal_handle->canceled(result);
            RCLCPP_INFO(this->get_logger(), "Goal Canceled");
            return;
         }

         sequence.push_back(sequence[i] + sequence[i-1]);
         goal_handle->publish_feedback(feedback);
         RCLCPP_INFO(this->get_logger(), "Publish_Feedback");
         loop_rate.sleep();
      }

      if(rclcpp::ok())
      {
         result->sequence = sequence;
         goal_handle->succeed(result);
         RCLCPP_INFO(this->get_logger(), "Goal succeeded");
      }
   }

   rclcpp_action::CancelResponse cancelCallback(const std::shared_ptr<rclcpp_action::ServerGoalHandle<dmarm_msgs::action::Fibonacci>> goal_handle)
   {
      RCLCPP_INFO(this->get_logger(), "Received request to cancel the goal");
      return rclcpp_action::CancelResponse::ACCEPT;

   }
};
}


RCLCPP_COMPONENTS_REGISTER_NODE(dmarm_cpp_examples::SimpleActionServer)
