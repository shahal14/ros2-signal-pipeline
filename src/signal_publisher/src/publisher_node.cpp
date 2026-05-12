#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"
#include "std_msgs/msg/float32.hpp"
#include <cmath>
#include <random>
#include <chrono>

using namespace std::chrono_literals;
using Int32   = std_msgs::msg::Int32;
using Float32 = std_msgs::msg::Float32;

class SignalPublisher : public rclcpp::Node {
public:
  SignalPublisher() : Node("signal_publisher"), t_(0.0) {
    pub_int_   = create_publisher<Int32>("signal/int", 10);
    pub_float_ = create_publisher<Float32>("signal/float", 10);
    timer_ = create_wall_timer(100ms,
      std::bind(&SignalPublisher::publish_cb, this));
    RCLCPP_INFO(get_logger(), "Publisher started at 10 Hz");
  }

private:
  void publish_cb() {
    std::normal_distribution<double> noise(0.0, 0.3);
    double sig = 2.0 * std::sin(2 * M_PI * 1.0 * t_)
               + 1.0 * std::sin(2 * M_PI * 3.0 * t_)
               + noise(rng_);
    t_ += 0.1;

    Int32 int_msg;
    int_msg.data = static_cast<int32_t>(sig * 100);

    Float32 flt_msg;
    flt_msg.data = static_cast<float>(sig);

    pub_int_->publish(int_msg);
    pub_float_->publish(flt_msg);
  }

  rclcpp::Publisher<Int32>::SharedPtr   pub_int_;
  rclcpp::Publisher<Float32>::SharedPtr pub_float_;
  rclcpp::TimerBase::SharedPtr          timer_;
  double t_;
  std::mt19937 rng_{std::random_device{}()};
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SignalPublisher>());
  rclcpp::shutdown();
  return 0;
}
