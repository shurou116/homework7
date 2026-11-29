from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    teleop = LaunchConfiguration('teleop')
    teleop_prefix = LaunchConfiguration('teleop_prefix')

    return LaunchDescription([
        DeclareLaunchArgument(
            'teleop',
            default_value='true',
            description='Start turtle_teleop_key in a new terminal'),
        DeclareLaunchArgument(
            'teleop_prefix',
            default_value='gnome-terminal --',
            description='Command prefix used to open the teleop terminal'),

        Node(
            package='turtlesim',
            executable='turtlesim_node',
            name='turtlesim',
            output='screen'),

        Node(
            package='turtle_bringup',
            executable='spawn_robotz',
            output='screen'),

        Node(
            package='C_navigation',
            executable='turtle_tf_broadcaster',
            output='screen'),

        Node(
            package='C_navigation',
            executable='turtle_follower',
            output='screen'),

        Node(
            package='turtlesim',
            executable='turtle_teleop_key',
            prefix=teleop_prefix,
            emulate_tty=True,
            output='screen',
            condition=IfCondition(teleop)),
    ])
