target_include_directories(tiaraCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(tiaraCore PRIVATE

AudioPort.cpp
AudioPortBase.cpp
CartPort.cpp
CartPortBase.cpp
ControlPort.cpp
ControlPortBase.cpp
VideoPort.cpp
VideoPortBase.cpp

)
