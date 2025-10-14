#!/bin/bash

# Dieses Skript kann von überall ausgeführt werden.
# Es ermittelt seinen eigenen Speicherort und leitet davon die Pfade ab.
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# Setze die gewünschte ROS_DOMAIN_ID für diese Sitzung
export ROS_DOMAIN_ID=11
echo "ROS_DOMAIN_ID für diese Sitzung auf ${ROS_DOMAIN_ID} gesetzt."
echo ""

# Dieses Skript öffnet den UDP-Port 8888, der für den micro-ROS Agenten benötigt wird.
# Es erfordert sudo-Rechte, um die Firewall-Regeln zu ändern.

echo "Öffne UDP-Port 8888 für micro-ROS..."

# Füge die Firewall-Regel hinzu, um eingehenden Verkehr auf Port 8888/udp zu erlauben.
sudo ufw allow 8888/udp

echo "Firewall-Regel hinzugefügt."
echo ""
echo "Aktueller Firewall-Status:"

# Zeige den aktuellen Status der Firewall an, damit die Regel überprüft werden kann.
sudo ufw status verbose

echo "Sourcing ROS 2 Workspace..."
source "${SCRIPT_DIR}/install/setup.bash"

echo "Sourcing Micro-ROS Workspace..."
source ~/micro_ros_ws/install/setup.bash

echo "Starting Rover Launch File..."
# Das Launch-File erbt jetzt die oben gesetzte ROS_DOMAIN_ID
ros2 launch remote_ctrl rover_joy_control.launch.py
