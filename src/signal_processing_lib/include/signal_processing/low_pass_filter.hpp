// low_pass_filter.hpp
#pragma once
#include <stdexcept>

template <typename T>
class LowPassFilter {
public:
  // alpha: 0.0 (heavy smoothing) to 1.0 (no smoothing)
  explicit LowPassFilter(double alpha)
    : alpha_(alpha), prev_output_(0.0), initialized_(false) {
    if (alpha < 0.0 || alpha > 1.0)
      throw std::invalid_argument("Alpha must be in [0, 1]");
  }

  double update(T sample) {
    double x = static_cast<double>(sample);
    if (!initialized_) {
      prev_output_ = x;
      initialized_ = true;
    }
    prev_output_ = alpha_ * x + (1.0 - alpha_) * prev_output_;
    return prev_output_;
  }

  void reset() { initialized_ = false; prev_output_ = 0.0; }

private:
  double alpha_;
  double prev_output_;
  bool initialized_;
};