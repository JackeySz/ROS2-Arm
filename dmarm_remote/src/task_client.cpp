#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <dmarm_msgs/action/dmarm_task.hpp> // 假设这是您的动作消息头文件

using DmarmTask = dmarm_msgs::action::DmarmTask;
using GoalHandleDmarmTask = rclcpp_action::ClientGoalHandle<DmarmTask>;

class DmarmClient : public rclcpp::Node
{
public:
  DmarmClient() : Node("task_client")
  {
    client_ = rclcpp_action::create_client<DmarmTask>(this, "task_server"); // 动作名称应与服务器task_server名称一样
  }

  void send_goal(int task_number)
  {
    if (!client_->wait_for_action_server(std::chrono::seconds(30))) {
      RCLCPP_ERROR(this->get_logger(), "Action server not available after waiting");
      return;
    }

    auto goal_msg = DmarmTask::Goal();
    goal_msg.task_number = task_number; // 设置 task_number 的值

    auto send_goal_options = rclcpp_action::Client<DmarmTask>::SendGoalOptions();
    send_goal_options.goal_response_callback = 
    [this](const GoalHandleDmarmTask::SharedPtr & goal_handle) {
        if (!goal_handle) {
            RCLCPP_ERROR(this->get_logger(), "Goal was rejected by server");
        } else {
            RCLCPP_INFO(this->get_logger(), "Goal accepted by server");
        }
    };
    send_goal_options.result_callback = 
      [this](const GoalHandleDmarmTask::WrappedResult & result) {
        if (result.result->success) {
          RCLCPP_INFO(this->get_logger(), "Goal succeeded");
        } else {
          RCLCPP_WARN(this->get_logger(), "Goal failed or was canceled");
        }
      };

    client_->async_send_goal(goal_msg, send_goal_options);
    RCLCPP_INFO(this->get_logger(), "Goal sent with task_number = %d", task_number);
  }

private:
  rclcpp_action::Client<DmarmTask>::SharedPtr client_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<DmarmClient>();
  // 示例：发送 task_number 为 0 或 1
  node->send_goal(1); // 修改这里的值以测试不同任务，例如改为 1
  // node->send_goal(1); // 取消注释以发送 task_number = 1
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}