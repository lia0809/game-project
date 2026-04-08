cmake_minimum_required(VERSION 3.10)
project(RPG_Game)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 Allegro 库
if(APPLE AND EXISTS "/opt/homebrew/include/allegro5")
    set(ALLEGRO_INCLUDE_DIR "/opt/homebrew/include")
    set(ALLEGRO_LIB_DIR "/opt/homebrew/lib")

    find_library(ALLEGRO_LIBRARY allegro PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
    find_library(ALLEGRO_MAIN_LIBRARY allegro_main PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
    find_library(ALLEGRO_IMAGE_LIBRARY allegro_image PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
    find_library(ALLEGRO_FONT_LIBRARY allegro_font PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
    find_library(ALLEGRO_TTF_LIBRARY allegro_ttf PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
    find_library(ALLEGRO_PRIMITIVES_LIBRARY allegro_primitives PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
    find_library(ALLEGRO_AUDIO_LIBRARY allegro_audio PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
    find_library(ALLEGRO_ACODEC_LIBRARY allegro_acodec PATHS ${ALLEGRO_LIB_DIR} REQUIRED NO_DEFAULT_PATH)
else()
    find_package(Allegro REQUIRED COMPONENTS
        allegro
        allegro_main
        allegro_image
        allegro_font
        allegro_ttf
        allegro_primitives
        allegro_audio
        allegro_acodec
    )
endif()

# 收集源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.h")

# 创建可执行文件
add_executable(rpg_game ${SOURCES} ${HEADERS})

# 链接库
target_link_libraries(rpg_game
    ${ALLEGRO_LIBRARY}
    ${ALLEGRO_MAIN_LIBRARY}
    ${ALLEGRO_IMAGE_LIBRARY}
    ${ALLEGRO_FONT_LIBRARY}
    ${ALLEGRO_TTF_LIBRARY}
    ${ALLEGRO_PRIMITIVES_LIBRARY}
    ${ALLEGRO_AUDIO_LIBRARY}
    ${ALLEGRO_ACODEC_LIBRARY}
)

# 包含目录
target_include_directories(rpg_game PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${ALLEGRO_INCLUDE_DIR}
)

# 复制资源文件
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
