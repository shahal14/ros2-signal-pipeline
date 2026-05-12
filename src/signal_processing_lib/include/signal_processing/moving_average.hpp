// moving_average.hpp
#pragma once
#include <deque>
#include <numeric>
#include <stdexcept>

template <typename T>
class MovingAverage {
public:
  explicit MovingAverage(size_t window_size)
    : window_size_(window_size), sum_(0) {
    if (window_size == 0)
      throw std::invalid_argument("Window size must be > 0");
  }

  // Feed one sample, get filtered output
  double update(T sample) {
    window_.push_back(sample);
    sum_ += static_cast<double>(sample);
    if (window_.size() > window_size_) {
      sum_ -= static_cast<double>(window_.front());
      window_.pop_front();
    }
    return sum_ / window_.size();
  }

  void reset() { window_.clear(); sum_ = 0; }

private:
  size_t window_size_;
  std::deque<T> window_;
  double sum_;
};