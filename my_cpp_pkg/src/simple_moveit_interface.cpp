#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.hpp>
#include <memory>

void move_robot(std::shared_ptr<rclcpp::Node> node)
{
    auto arm_move_group = moveit::planning_interface::MoveGroupInterface(node, "arm");

    std::vector<double> arm_joint_goal {1.2, 0.5, -0.5, 0.0, 0.0, 0.0};

    bool arm_within_bounds = arm_move_group.setJointValueTarget(arm_joint_goal);

    if(!arm_within_bounds)
    {
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Target joint position were outside the limit");
        return;
    }

    moveit::planning_interface::MoveGroupInterface::Plan arm_plan;

    bool arm_plan_success = arm_move_group.plan(arm_plan) == moveit::core::MoveItErrorCode::SUCCESS;

    if(arm_plan_success)
    {
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Planner Succeed, moving the arm");
        arm_move_group.move();
    }
    else
    {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "one or more planners failed");
        return;
    }

}


int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("simple_moveit_interface");

    move_robot(node);

    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}
