target_include_directories(tiaraCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(tiaraCore PRIVATE

MediaError.cpp
MediaFile.cpp
AnyFile.cpp

CartFile.cpp
Script.cpp
Snapshot.cpp

)

add_subdirectory(Cartridges)
