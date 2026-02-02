from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import LaunchConfiguration

def generate_launch_description():
    depth = LaunchConfiguration('depth', default='10')
    reliable = LaunchConfiguration('reliable', default='true')

    talker = Node(
        package='topic_qos_playground_cpp',
        executable='qos_talker',
        name='qos_talker',
        parameters=[{'depth': depth, 'reliable': reliable}],
        output='screen'
    )

    listener = Node(
        package='topic_qos_playground_cpp',
        executable='qos_listener',
        name='qos_listener',
        parameters=[{'depth': depth, 'reliable': reliable}],
        output='screen'
    )

    return LaunchDescription([talker, listener])

