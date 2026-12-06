#include <cmath>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h"
#include "tf2_ros/static_transform_broadcaster.h"

class StaticTfBroadcaster : public rclcpp::Node
{
public:
  StaticTfBroadcaster()
  : Node("static_tf_broadcaster")
  {
    broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
    publishStaticTransform();
  }

private:
  void publishStaticTransform()
  {
    geometry_msgs::msg::TransformStamped transform;
    transform.header.stamp = now();
    transform.header.frame_id = "base_link";
    transform.child_frame_id = "laser";

    transform.transform.translation.x = 0.35;
    transform.transform.translation.y = 0.0;
    transform.transform.translation.z = 0.18;

    const double roll = 0.0;
    const double pitch = -10.0 * M_PI / 180.0;
    const double yaw = 0.0;

    tf2::Quaternion q;
    q.setRPY(roll, pitch, yaw);
    transform.transform.rotation.x = q.x();
    transform.transform.rotation.y = q.y();
    transform.transform.rotation.z = q.z();
    transform.transform.rotation.w = q.w();

    broadcaster_->sendTransform(transform);
    RCLCPP_INFO(
      get_logger(),
      "Static transform published: base_link -> laser (x=%.2f, y=%.2f, z=%.2f, pitch=%.4f rad)",
      transform.transform.translation.x, transform.transform.translation.y,
      transform.transform.translation.z, pitch);
  }

  std::shared_ptr<tf2_ros::StaticTransformBroadcaster> broadcaster_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StaticTfBroadcaster>());
  rclcpp::shutdown();
  return 0;
}