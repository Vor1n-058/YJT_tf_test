# tf_demo

TF2 坐标变换示例功能包，包含静态广播、动态广播与监听节点。

## 编译

```bash
cd ~/tf_task_ws
colcon build --packages-select tf_demo
source install/setup.bash
```

## 节点说明

| 节点 | 可执行文件 | 说明 |
| --- | --- | --- |
| 静态坐标广播 | `static_tf_broadcaster` | 发布 `base_link -> laser` 静态变换（x=0.35, y=0.0, z=0.18, pitch=-10°） |
| 动态坐标广播 | `dynamic_tf_broadcaster` | 订阅 `/turtle1/pose`，发布 `world -> turtle1` 动态变换 |
| 坐标监听 | `tf_listener` | 每 1 秒打印一次 `base_link -> laser` 的平移与旋转 |

## 启动指令

### 1. 静态坐标广播 + 监听

```bash
# 终端 1
ros2 run tf_demo static_tf_broadcaster

# 终端 2
ros2 run tf_demo tf_listener
```

### 2. 动态坐标广播（需要小乌龟）

```bash
# 终端 1
ros2 run turtlesim turtlesim_node

# 终端 2
ros2 run tf_demo dynamic_tf_broadcaster
```

### 3. 查看坐标变换

```bash
ros2 run tf2_ros tf2_echo base_link laser
ros2 run tf2_ros tf2_echo world turtle1
```