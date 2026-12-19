target_include_directories(tiaraCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(tiaraCore PRIVATE

Audio.cpp
AudioStream.cpp
BeamTraps.cpp
Ball.cpp
Missile.cpp
Player.cpp
Playfield.cpp
TIABase.cpp
TIA.cpp
TIAComponents.cpp
Sampler.cpp
LogicAnalyzer.cpp
LogicAnalyzerBase.cpp
XRay.cpp
XRayBase.cpp

)
