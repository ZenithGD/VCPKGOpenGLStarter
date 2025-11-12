# VCPKG + CMake OpenGL Starter project
A minimal starter project to quickly bootstrap OpenGL projects

## Requirements
- CMake >=3.23
- Visual Studio 2022 (not tested in Linux yet but planned to work on Linux as well)
- VCPKG

## Project structure
The project is separated in 4 folders:
- The source and header folders that contain all of the code (`src`, `include`)
- The folder containing the external libraries, if any
- The folder containing the shader sources
Additionally, the `tools` folder contains useful scripts and utilities for building etc...

The project also comes bundled with some useful libraries, the list can be seen in the `vcpkg.json` manifest.

## Getting started
You can compile this easily using the bundled script inside `tools`. The main source already contains a basic OpenGL application and some simple utility functions, as well as a tiny library as an example. For your project, you can change the names of the libraries and folders as you please, but keep in mind that you'll have to modify the appropriate `CMakeLists.txt` files.

TODO write more details and explanations
