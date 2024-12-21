# Cross vars
OBJ_DIR = source/obj
INCLUDE_DIR = include

# Vars for Linux compilation
CXX_UNIX = g++
CXXFLAGS_UNIX = -std=c++17 -Wall -I$(INCLUDE_DIR) -m64
SRC = main.cpp tasks.cpp utils.cpp cmdapi.cpp data.cpp
OBJ_UNIX = $(SRC:%.cpp=source/obj/%_unix.o)
OUT_UNIX = Tmanager

# Vars for Windows compilation (cross-compiler)
CXX_WIN = x86_64-w64-mingw32-g++
CXXFLAGS_WIN = -std=c++17 -Wall -D_WIN32 -I$(INCLUDE_DIR)
OBJ_WIN = $(SRC:%.cpp=source/obj/%_win.o)
OUT_WIN = Tmanager.exe

# Default Rule - compile for Windows
all: windows

# Rule to compile and link for Unix
unix: $(OBJ_UNIX)
	$(CXX_UNIX) $(OBJ_UNIX) -o $(OUT_UNIX) -lncurses

# Rule to compile and link for Windows
windows: $(OBJ_WIN)
	$(CXX_WIN) $(CXXFLAGS_WIN) $(OBJ_WIN) -o $(OUT_WIN)

# Rule to compile .cpp to .o for Unix
source/obj/%_unix.o: source/%.cpp
	mkdir -p $(OBJ_DIR)
	$(CXX_UNIX) $(CXXFLAGS_UNIX) -c $< -o $@

# Rule to compile .cpp to .o for Windows
source/obj/%_win.o: source/%.cpp
	@if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
	$(CXX_WIN) $(CXXFLAGS_WIN) -c $< -o $@

# Clean-up rules
clean_windows:
	del /f $(OBJ_DIR)\*_win.o $(OUT_WIN)

clean_unix:
	rm -f $(OBJ_DIR)/*_unix.o $(OUT_UNIX)

clean:
	@if [ "$(OS)" = "Windows_NT" ]; then \
		$(MAKE) clean_windows; \
	else \
		$(MAKE) clean_unix; \
	fi

# Querido MinGW, ojala te caiga un camion encima
