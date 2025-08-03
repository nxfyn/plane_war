cmake_minimum_required(VERSION 3.10)
project(PlaneWar)

set(CMAKE_CXX_STANDARD 17)

# 查找SFML
find_package(SFML 2.5 COMPONENTS graphics audio window system REQUIRED)

# 添加可执行文件
add_executable(plane_war 
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Bullet.cpp
)

# 链接SFML库
target_link_libraries(plane_war sfml-graphics sfml-audio sfml-window sfml-system)

# 复制资源文件到构建目录
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})