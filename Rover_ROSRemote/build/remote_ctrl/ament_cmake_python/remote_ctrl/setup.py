from setuptools import find_packages
from setuptools import setup

setup(
    name='remote_ctrl',
    version='0.0.0',
    packages=find_packages(
        include=('remote_ctrl', 'remote_ctrl.*')),
)
