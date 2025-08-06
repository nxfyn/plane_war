CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2
# 动态链接（默认）
LDFLAGS_DYNAMIC = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
# 静态链接
LDFLAGS_STATIC = -static -lsfml-graphics-s -lsfml-window-s -lsfml-system-s -lsfml-audio-s \
                 -lfreetype -lGL -lX11 -lXrandr -ludev -lopenal -lvorbisfile -lvorbis \
                 -logg -lFLAC -pthread

SRCS = src/main.cpp src/Game.cpp src/Player.cpp src/Enemy.cpp src/Bullet.cpp src/Explosion.cpp src/SoundManager.cpp src/Menu.cpp src/Particle.cpp src/PowerUp.cpp src/CollisionHandler.cpp src/SupportPlane.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = game
TARGET_STATIC = plane_war_static

# 默认构建动态链接版本
all: $(TARGET)

# 动态链接版本
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS_DYNAMIC)

# 静态链接版本
static: $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET_STATIC) $(LDFLAGS_STATIC)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET_STATIC)

run: $(TARGET)
	./$(TARGET)

# 检查动态库依赖
check-deps:
	ldd $(TARGET) || echo "Build the dynamic version first"

# 打包发布版本（使用静态链接）
release: static
	strip $(TARGET_STATIC)
	@echo "Static binary created: $(TARGET_STATIC)"
	@echo "File size: $$(du -h $(TARGET_STATIC) | cut -f1)"