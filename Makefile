# Simple cross-platform Makefile for the project
# - Builds all .cpp files in src/
# - Uses headers from inc/
# - Tries pkg-config for SDL2, falls back to common flags

CXX := g++
SRC_DIR := src
INC_DIR := inc
OBJ_DIR := obj
BIN := game

SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))

# Try pkg-config first (common on Linux/macOS and MSYS2/MinGW if pkg-config installed)
PKG_CFLAGS := $(shell pkg-config --cflags sdl2 SDL2_image SDL2_mixer SDL2_ttf 2>/dev/null)
PKG_LIBS := $(shell pkg-config --libs sdl2 SDL2_image SDL2_mixer SDL2_ttf 2>/dev/null)

ifeq ($(PKG_CFLAGS),)
SDL_CFLAGS := -I/usr/include/SDL2
SDL_LIBS := -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf
else
SDL_CFLAGS := $(PKG_CFLAGS)
SDL_LIBS := $(PKG_LIBS)
endif

CXXFLAGS := -std=c++11 -Wall -I$(INC_DIR) $(SDL_CFLAGS)
LDFLAGS := $(SDL_LIBS)

ifeq ($(OS),Windows_NT)
MKDIR_CMD := if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"
RM_CMD := if exist "$(OBJ_DIR)" rmdir /S /Q "$(OBJ_DIR)" & if exist "$(BIN).exe" del /Q "$(BIN).exe"
EXE := .exe
RUN_CMD := .\\$(BIN)$(EXE)
else
MKDIR_CMD := mkdir -p $(OBJ_DIR)
RM_CMD := rm -rf $(OBJ_DIR) $(BIN)
EXE :=
RUN_CMD := ./$(BIN)
endif

.PHONY: all clean run

all: $(BIN) 

$(BIN): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@$(EXE) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	@$(MKDIR_CMD)

clean:
	@$(RM_CMD)

run: all
	@$(RUN_CMD)