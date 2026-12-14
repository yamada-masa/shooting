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

# 旧プロトは削除済み (整理ルール4)

# 新3本: グラディウス/斑鳩/スターフォックス風 + 日本語 + コントローラー
add_executable(game_side src/g1_side.cpp src/drama.cpp src/forms.cpp src/texdraw.cpp src/assets.cpp src/screen.cpp)
link_win(game_side)
# ROMは必ずプロジェクト直下に shooting.exe として出す (g1試作を本体扱い)
# 退避済み開発ビルドは _archived_build_fresh2/ を参照（現行は build/）。直下へコピーする
add_custom_command(TARGET game_side POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:game_side> ${CMAKE_SOURCE_DIR}/../shooting.exe
  COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_SOURCE_DIR}/build/drama
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/../docs/drama/assets.json ${CMAKE_SOURCE_DIR}/build/drama/assets.json
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/../docs/drama/stage1.json ${CMAKE_SOURCE_DIR}/build/drama/stage1.json
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/../docs/drama/stage2.json ${CMAKE_SOURCE_DIR}/build/drama/stage2.json
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/../docs/drama/stage3.json ${CMAKE_SOURCE_DIR}/build/drama/stage3.json)
add_executable(game_command src/g2_command.cpp src/assets.cpp src/screen.cpp)
link_win(game_command)
add_executable(game_qte src/g3_qte.cpp src/screen.cpp)
link_win(game_qte)
