target_include_directories(tiaraCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(tiaraCore PRIVATE

CoreError.cpp
DefaultsTable.cpp
Emulator.cpp
EmulatorBase.cpp
GuardList.cpp
Host.cpp
Option.cpp
SubComponent.cpp
Suspension.cpp

)
