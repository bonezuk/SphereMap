cmake_minimum_required(VERSION 3.16)

project(spheremap VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui)
qt_standard_project_setup()

qt_add_executable(spheremap
	BIOStream.cxx
	BIOStream.h
	CommonFunctions.cxx
	CommonFunctions.h
	CommonTypes.h
	MapProjection.cxx
	MapProjection.h
	PolarCoordinates.cxx
	PolarCoordinates.h
	SphereMap.cxx    
)

target_link_libraries(spheremap PRIVATE Qt6::Core Qt6::Gui)
