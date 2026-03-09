# ROS2-Arm
环境：Ubuntu 24.02 + ROS2 Jazzy + Gazebo + Moveit2

dmarm_bringup文件夹:
运行 real_robot.launch.py         
运行 simulated_robot.launch.py   ->启动gazebo和moveit2

dmarm_remote文件夹：
任务客户端和服务器，用于发送命令给moveit2并执行动作
运行 remote_interface.launch.py

dmarm_controller文件夹： 
用来发送目标位姿 给下位机（未连接）

dmarm_msgs文件夹：
用于定义动作任务变量 与dmarm_remote联系

my_manipulator_arm_pkg文件夹：
包含rviz,urdf等关键组件

my_cpp_pkg文件夹：
主要是模板代码
