cmake_minimum_required(VERSION 3.20)
project(overdrive_proto LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# raylib 5.5 (箱だけ。外部アセット不要)
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.5
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

function(link_win t)
  target_link_libraries(${t} PRIVATE raylib)
  if (WIN32)
    target_link_libraries(${t} PRIVATE winmm gdi32 opengl32 kernel32 user32 shell32)
  endif()
endfunction()

# 旧プロト (参考用に残す)
add_executable(overdrive src/main.cpp)
link_win(overdrive)
add_executable(cine_proto src/cine.cpp)
link_win(cine_proto)
add_executable(card_proto src/card.cpp)
link_win(card_proto)

# 新3本: 全く別のゲーム + 日本語 + コントローラー
add_executable(game_side src/g1_side.cpp)
link_win(game_side)
add_executable(game_command src/g2_command.cpp)
link_win(game_command)
add_executable(game_qte src/g3_qte.cpp)
link_win(game_qte)
