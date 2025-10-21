from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import ExecuteProcess, SetEnvironmentVariable

def generate_launch_description():
    """
    Generiert die Launch-Beschreibung zum Starten der Rover-Steuerung.
    - Startet die joy_node zum Lesen des Joysticks.
    - Startet die joy_to_rover_node zur Verarbeitung der Daten.
    - Startet ein neues Terminal, um die ausgegebenen Steuerbefehle anzuzeigen.
    - Startet den micro-ROS Agenten.
    """
	
    desired_ros_domain_id = '17'
    
    # 1. Startet die joy_node aus dem 'joy' Paket
    joy_node = Node(
        package='joy',
        executable='joy_node',
        name='joy_node'
    )

    # 2. Startet Ihre joy_to_rover_node aus dem 'remote_ctrl' Paket
    joy_to_rover_node = Node(
        package='remote_ctrl',
        executable='joy_to_rover_node',
        name='joy_to_rover_node'
    )

    # 3. Startet ein neues Terminal (xterm) und führt 'ros2 topic echo' aus.
    #    Hinweis: 'xterm' muss installiert sein (sudo apt install xterm).
    #    Sie können 'xterm -e' durch den Befehl für Ihr bevorzugtes Terminal ersetzen,
    #    z.B. 'gnome-terminal --'.
    topic_echo_process = ExecuteProcess(
        cmd=['xterm', '-e', 'ros2', 'topic', 'echo', '/rover_remote_com'],
        shell=True
    )

    # 4. Startet den micro-ROS Agenten.
    #    Dieser Node verbindet den ROS 2 DDS-Graphen mit dem Microcontroller.
    #    Stellen Sie sicher, dass der 'micro_ros_agent' im ROS-Umfeld gefunden wird
    #    (d.h. die Workspaces wurden gesourced).
    #    Verwendet eine UDPv4-Verbindung auf Port 8888.
    micro_ros_agent_process = ExecuteProcess(
        cmd=['xterm', '-e', 'ros2', 'run', 'micro_ros_agent', 'micro_ros_agent', 'udp4', '--port', '8888', '-v6'],
        shell=True
    )

    # 5. Startet die connection_WD_micROS Node aus dem 'connection_WD' Paket
    #    Diese Node verarbeitet Nachrichten für den Watchdog.
    connection_wd_node = Node(
        package='connection_WD',
        executable='connection_WD_micROS',
        name='connection_wd_micros_node'
    )

    # Fügen Sie alle Aktionen zur LaunchDescription hinzu
    return LaunchDescription([SetEnvironmentVariable(name='ROS_DOMAIN_ID', value=desired_ros_domain_id), 
                             joy_node, joy_to_rover_node, topic_echo_process, 
                             connection_wd_node, micro_ros_agent_process])
