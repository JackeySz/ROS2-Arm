/**************************/
编译工程： colcon build
将工程的bash地址添加到ros2的.bashrc中：gedit .bashrc
新建功能包：ros2 pkg create my_cpp_pkg --build-type ament_cmake --dependencies rclcpp
进入src目录并打开vscode: code .
移除当前目录下的文件夹：rm -r build/ install log/
编译特定的一个package: colcon build --packages-select my_cpp_pkg
创建一个cpp文件：touch xxx.cpp

执行程序需要在Cmakelist添加可执行文件，依赖和安装文件
add_executable(cpp_node src/my_first_node.cpp)
ament_target_dependencies(cpp_node rclcpp)

install(TARGETS
  cpp_node
  DESTINATION lib/${PROJECT_NAME}
)
source: . install/setup.bash
	source .bashrc

执行cpp文件： ros2 run 功能包名 可执行文件中的节点名称
查询bashrc：cat .bashrc
列出所有正在运行的节点：ros2 node list
查询节点的详细信息： ros2 node info /节点名
查询如何使用： ros2 node -h
/**************************/


/**************************/
终端下的复制粘贴：ctrl+shift+c/v
如果忘记文件名称可以按两次tab，会显示 
/**************************/

/**************************/
节点名称不能重复
如果需要多次启动同一个节点，比如有多个一样的传感器，就需要对
节点重命名：ros2 run 功能包 节点名 --ros-args -r __node:=重命名
/**************************/

/**************************/
RQT
启动节点图表：rqt_graph
/**************************/

/**************************/
Turtlesim
启动显示节点：ros2 run turtlesim turtlesim_node 
启动操作节点：ros2 run turtlesim turtle_teleop_key 
/**************************/

/**************************/
Topics
A topic is a named bus over which nodes exchange messages
列出所有tipic:ros2 topic list
显示话题信息：ros2 topic info /节点名
显示话题发布频率：ros2 topic hz /节点名
显示话题发布带宽：ros2 topic bw /节点名
实时订阅并显示指定话题数据:ros2 topic echo /节点名
/**************************/

/**************************/
ros2 bag
帮助菜单：ros2 bag -h
开启记录：ros2 bag record /节点名
开启记录并自定义bag名称：ros2 bag -o 自定义名称 record /节点名
查询信息：ros2 bag info bag名
运行bag: ros2 bag play bag名 (配合ros2 topic echo /节点名)


/**************************/

/**************************/
ros2 launch urdf_tutorial display.launch.py model:=/home/zhangshuo/ros2_ws/src/my_manipulator_arm_pkg/urdf/dmarm.urdf

获取参数列表：ros2 param list
获取参数值：ros2 param get /参数节点名 参数名
修改参数值：ros2 param get /参数节点名 参数名 修改的值

tf2:
ros2 run tf2_tools view_frames
ros2 run tf2_ros tf2_echo base_link link4
打开pdf： evince + 文件名

ros_service
ros2 service type /add_two_ints

/**************************/
ros2 control list_controllers


/**************************/
ros2 lifecycle nodes
ros2 lifecycle get /节点名
ros2 lifecycle set /节点名 可选命令
ros2 lifecycle list /节点名

杀死节点
ros2 node list
pkill -f /robot_state_publisher


查询USB
sudo dmesg | grep tty
lsusb
sudo chmod 666 /dev/ttyUSB0   打开串口权限

