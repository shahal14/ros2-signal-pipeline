#!/usr/bin/env python3
import sys
import os
sys.path.insert(0, '/home/shibi/ros2_ws/src/signal_processing_lib/build')

import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32, Float32, Float64
import signal_processing_py as sp

class PyProcessor(Node):
    def __init__(self):
        super().__init__('py_processor')
        self.ma_int   = sp.MovingAverageInt(5)
        self.ma_float = sp.MovingAverageFloat(5)
        self.lp_int   = sp.LowPassFilterInt(0.3)
        self.lp_float = sp.LowPassFilterFloat(0.3)

        self.create_subscription(Int32,   'signal/int',   self.cb_int,   10)
        self.create_subscription(Float32, 'signal/float', self.cb_float, 10)

        self.pub_ma_int   = self.create_publisher(Float64, 'filtered/py/ma/int',   10)
        self.pub_ma_float = self.create_publisher(Float64, 'filtered/py/ma/float', 10)
        self.pub_lp_int   = self.create_publisher(Float64, 'filtered/py/lp/int',   10)
        self.pub_lp_float = self.create_publisher(Float64, 'filtered/py/lp/float', 10)
        self.get_logger().info('Python processor ready')

    def pub(self, publisher, val):
        msg = Float64()
        msg.data = float(val)
        publisher.publish(msg)

    def cb_int(self, msg):
        self.pub(self.pub_ma_int, self.ma_int.update(msg.data))
        self.pub(self.pub_lp_int, self.lp_int.update(msg.data))

    def cb_float(self, msg):
        self.pub(self.pub_ma_float, self.ma_float.update(msg.data))
        self.pub(self.pub_lp_float, self.lp_float.update(msg.data))

def main():
    rclpy.init()
    rclpy.spin(PyProcessor())

if __name__ == '__main__':
    main()
