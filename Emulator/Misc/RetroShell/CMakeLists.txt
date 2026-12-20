target_include_directories(tiaraCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(tiaraCore PRIVATE

RSCommand.cpp
Console.cpp
CommandConsole.cpp
DebugConsole.cpp
RetroShell.cpp
TextStorage.cpp

)
