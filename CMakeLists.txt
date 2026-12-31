cmake_minimum_required(VERSION 3.28)

project(robada-pcApp LANGUAGES CXX)
set (CMAKE_CXX_STANDARD 23)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON) # this is important for making shared libraries work on windows.



# Warnings
# if (MSVC)
#     # warning level 4
#     add_compile_options(/W4)
# else()
#     # additional warnings
#     add_compile_options(-Wall -Wextra -Wpedantic)
# endif()


# simpleBLE
set(SIMPLEBLE_INSTALL OFF)              # Makes it so there aren't any installation rules. Which we probably don't want.
add_subdirectory(simpleble/simpleble)

# wxWidgets
set(wxUSE_STL ON)           # Seems like a good idea.
set(wxUSE_DETECT_SM OFF)    # This is an option for the wxgtk part of wxWidgets. Got some strange linker error so I disabled the feature it was coming from. 
                            # This should only do anything on linux.
set(wxBUILD_SHARED OFF)     # For whatever reason wxWidgets doesn't seem to work as dynamic libraries on Windows for me? 
                            # (https://forums.wxwidgets.org/viewtopic.php?t=50339)z
add_subdirectory(wxWidgets)

# FCLI
set(FCLI_USE_EXAMPLES OFF)
add_subdirectory(FCLI)



# RobadaLib
add_library(robadaLib SHARED "src/robadaLib/private/robadaLib/RequestQueue.cpp" 
"src/robadaLib/public/robadaLib/RobadaLib.cpp" "src/robadaLib/public/robadaLib/Robada.cpp" "src/robadaLib/public/robadaLib/Motor.cpp")
target_include_directories(robadaLib PRIVATE "include/robadaLib/private")
target_include_directories(robadaLib PUBLIC "include/robadaLib/public")
target_link_libraries(robadaLib simpleble::simpleble)

# pcAppCore
# shared code that both the console and gui versions use.
add_library(pcAppCore STATIC 
"src/core/robadaCLI/Engine.cpp" "src/core/robadaCLI/MotorType.cpp"
"src/core/GamepadMode.cpp")
target_link_libraries(pcAppCore  wx::net wx::core wx::base)

target_include_directories(pcAppCore PUBLIC "include/core")
target_include_directories(pcAppCore PUBLIC "include/robadaLib/public")
#target_include_directories(pcAppCore PUBLIC "FCLI/include")


target_link_libraries(pcAppCore robadaLib)
target_link_libraries(pcAppCore FCLI)


# GUI pcApp
add_executable(pcApp WIN32 "src/gui/main.cpp" "src/gui/PwmPanel.cpp" "src/gui/ConsolePanel.cpp" "src/gui/PwmMotorControl.cpp")

target_include_directories(pcApp PUBLIC "include/gui")
target_include_directories(pcApp PUBLIC "include/robadaLib/public")
target_include_directories(pcApp PUBLIC "include/core")

target_link_libraries(pcApp robadaLib)
target_link_libraries(pcApp pcAppCore)
target_link_libraries(pcApp  wx::net wx::core wx::base)

# Console pcApp
add_executable(pcAppConsole "src/console/main.cpp")
target_include_directories(pcAppConsole PUBLIC "include/console")
target_include_directories(pcAppConsole PUBLIC "include/core")

target_link_libraries(pcAppConsole pcAppCore)
target_link_libraries(pcAppConsole ${wxWidgets_LIBRARIES})