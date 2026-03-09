from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import TimerAction

def generate_launch_description():
    # 服务器节点
    task_server_node = Node(
        package = "dmarm_remote",
        executable = "task_server_node"
    )

    # 客户端节点 - 延迟5秒启动，确保服务器已经启动
    task_client_node = Node(
        package='dmarm_remote',
        executable='task_client',
        name='dmarm_client',
        output='screen',
        arguments=['0'],  # 发送任务1
        emulate_tty=True,
    )
    # 使用 TimerAction 延迟启动客户端
    delayed_client = TimerAction(
        period=5.0,
        actions=[task_client_node]
    )

    return LaunchDescription([
        task_server_node,
        delayed_client
    ])
