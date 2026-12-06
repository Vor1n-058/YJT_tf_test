#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "tf2/LinearMath/Quaternion.h"
#include "tf2/LinearMath/Matrix3x3.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"

using namespace std::chrono_literals;

class TfListener : public rclcpp::Node
{
public:
  TfListener()
  : Node("tf_listener")
  {
    buffer_ = std::make_shared<tf2_ros::Buffer>(get_clock());
    listener_ = std::make_shared<tf2_ros::TransformListener>(*buffer_);

    timer_ = create_wall_timer(1s, std::bind(&TfListener::timerCallback, this));
  }

private:
  void timerCallback()
  {
    try {
      auto t = buffer_->lookupTransform("base_link", "laser", tf2::TimePointZero);

      const auto & tr = t.transform.translation;
      const auto & q = t.transform.rotation;

      tf2::Quaternion quat(q.x, q.y, q.z, q.w);
      double roll, pitch, yaw;
      tf2::Matrix3x3(quat).getRPY(roll, pitch, yaw);

      RCLCPP_INFO(
        get_logger(),
        "Translation: x=%.3f y=%.3f z=%.3f | Rotation (RPY): roll=%.4f pitch=%.4f yaw=%.4f",
        tr.x, tr.y, tr.z, roll, pitch, yaw);
    } catch (const tf2::TransformException & ex) {
      RCLCPP_WARN(get_logger(), "Could not transform base_link to laser: %s", ex.what());
    }
  }

  std::shared_ptr<tf2_ros::Buffer> buffer_;
  std::shared_ptr<tf2_ros::TransformListener> listener_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TfListener>());
  rclcpp::shutdown();
  return 0;
}