from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package="diagnostics_status_publisher",
            executable="diagnostics_status_publisher_node",
            name="diagnostics_status_publisher",
            output="screen",
        )
    ])
