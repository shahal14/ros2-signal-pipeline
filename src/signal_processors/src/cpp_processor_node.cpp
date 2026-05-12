#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"
#include "std_msgs/msg/float32.hpp"
#include "std_msgs/msg/float64.hpp"
#include "signal_processing/moving_average.hpp"
#include "signal_processing/low_pass_filter.hpp"

using Int32   = std_msgs::msg::Int32;
using Float32 = std_msgs::msg::Float32;
using Float64 = std_msgs::msg::Float64;

class CppProcessor : public rclcpp::Node {
public:
  CppProcessor()
  : Node("cpp_processor"),
    ma_int_(5), ma_float_(5),
    lp_int_(0.3), lp_float_(0.3)
  {
    sub_int_ = create_subscription<Int32>(
      "signal/int", 10,
      [this](Int32::SharedPtr msg) {
        publish(pub_ma_int_,   ma_int_.update(msg->data));
        publish(pub_lp_int_,   lp_int_.update(msg->data));
      });

    sub_float_ = create_subscription<Float32>(
      "signal/float", 10,
      [this](Float32::SharedPtr msg) {
        publish(pub_ma_float_, ma_float_.update(msg->data));
        publish(pub_lp_float_, lp_float_.update(msg->data));
      });

    pub_ma_int_   = create_publisher<Float64>("filtered/cpp/ma/int",   10);
    pub_ma_float_ = create_publisher<Float64>("filtered/cpp/ma/float", 10);
    pub_lp_int_   = create_publisher<Float64>("filtered/cpp/lp/int",   10);
    pub_lp_float_ = create_publisher<Float64>("filtered/cpp/lp/float", 10);

    RCLCPP_INFO(get_logger(), "C++ processor ready");
  }

private:
  void publish(rclcpp::Publisher<Float64>::SharedPtr & pub, double val) {
    Float64 msg;
    msg.data = val;
    pub->publish(msg);
  }

  rclcpp::Subscription<Int32>::SharedPtr   sub_int_;
  rclcpp::Subscription<Float32>::SharedPtr sub_float_;
  rclcpp::Publisher<Float64>::SharedPtr    pub_ma_int_, pub_ma_float_;
  rclcpp::Publisher<Float64>::SharedPtr    pub_lp_int_, pub_lp_float_;

  MovingAverage<int32_t> ma_int_;
  MovingAverage<float>   ma_float_;
  LowPassFilter<int32_t> lp_int_;
  LowPassFilter<float>   lp_float_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CppProcessor>());
  rclcpp::shutdown();
  return 0;
}
