#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <dmarm_msgs/action/dmarm_task.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <moveit/move_group_interface/move_group_interface.hpp>
#include <memory>
#include <thread>

using namespace std::placeholders;

namespace dmarm_remote
{
class TaskServer : public rclcpp::Node
{

public:
   explicit TaskServer(const rclcpp::NodeOptions& options = rclcpp::NodeOptions()) : Node("task_server", options)
   {
      action_server_ = rclcpp_action::create_server<dmarm_msgs::action::DmarmTask>(
         this, "task_server", std::bind(&TaskServer::goalCallback, this, _1, _2),
         std::bind(&TaskServer::cancelCallback, this, _1), 
         std::bind(&TaskServer::acceptedCallback, this, _1));

         RCLCPP_INFO(this->get_logger(), "starting the Action Server");
   }

private:
   rclcpp_action::Server<dmarm_msgs::action::DmarmTask>::SharedPtr action_server_;
   rclcpp_action::GoalResponse goalCallback(const rclcpp_action::GoalUUID& uuid, std::shared_ptr<const dmarm_msgs::action::DmarmTask::Goal> goal)
   {
      RCLCPP_INFO_STREAM(this->get_logger(), "Receive goal request with id: " << goal->task_number);
      return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
   }

   void acceptedCallback(const std::shared_ptr<rclcpp_action::ServerGoalHandle<dmarm_msgs::action::DmarmTask>> goal_handle)
   {
      std::thread{std::bind(&TaskServer::execute, this, _1), goal_handle}.detach(); //独立线程，客户端保持自由，不会等待服务器执行
   }

   void execute(const std::shared_ptr<rclcpp_action::ServerGoalHandle<dmarm_msgs::action::DmarmTask>> goal_handle) 
   {
      RCLCPP_INFO(this->get_logger(), "Executing goal");
      auto arm_move_group = moveit::planning_interface::MoveGroupInterface(shared_from_this(), "arm");

      std::vector<double> arm_joint_goal;
      if(goal_handle->get_goal()->task_number == 0)
      {
        arm_joint_goal = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
      }
      else if(goal_handle->get_goal()->task_number == 1)
      {
        arm_joint_goal = {-0.59, 2.04, -1.13, 0.069, 0.75, 0.38};
      }
      else 
      {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Invalid Task Number");
        return;
      }
      arm_move_group.setMaxAccelerationScalingFactor(1.0);
      arm_move_group.setMaxVelocityScalingFactor(1.0);
      // arm_move_group.setPlannerId("ompl");
      //set value target
      bool arm_within_bounds = arm_move_group.setJointValueTarget(arm_joint_goal);

      if(!arm_within_bounds)
      {
        RCLCPP_WARN(rclcpp::get_logger("rclcpp"), "Target joint position were outside limits");
        return;
      }

      arm_move_group.setPlannerId("RRTConnect");
      
      moveit::planning_interface::MoveGroupInterface::Plan arm_plan;
      
      //begin to plan
     bool arm_plan_success = arm_move_group.plan(arm_plan) == moveit::core::MoveItErrorCode::SUCCESS;
    
     if(arm_plan_success)
     {
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Planner succeed, moving the arm ");
        arm_move_group.move();
     }
     else
     {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "One or more planners failed");
        return;
     }

     auto result = std::make_shared<dmarm_msgs::action::DmarmTask::Result>();
     result->success = true;
     goal_handle->succeed(result);
     RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Goal succeed");
     
   }

   rclcpp_action::CancelResponse cancelCallback(const std::shared_ptr<rclcpp_action::ServerGoalHandle<dmarm_msgs::action::DmarmTask>> goal_handle)
   {
      RCLCPP_INFO(this->get_logger(), "Received request to cancel the goal");
      auto arm_move_group = moveit::planning_interface::MoveGroupInterface(shared_from_this(), "arm");

      arm_move_group.stop();
      return rclcpp_action::CancelResponse::ACCEPT;

   }
};
}


RCLCPP_COMPONENTS_REGISTER_NODE(dmarm_remote::TaskServer)
