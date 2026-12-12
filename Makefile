# Cross vars
OBJ_DIR = source/obj
INCLUDE_DIR = include

# Vars for Linux compilation
CXX_UNIX = g++
CXXFLAGS_UNIX = -std=c++17 -Wall -I$(INCLUDE_DIR) -m64
LDFLAGS_UNIX = -lncurses -ltinfo
SRC = main.cpp tasks.cpp utils.cpp cmdapi.cpp data.cpp
OBJ_UNIX = $(SRC:%.cpp=$(OBJ_DIR)/%_unix.o)
OUT_UNIX = Tmanager

# Vars for Windows compilation (cross-compiler)
CXX_WIN = x86_64-w64-mingw32-g++
CXXFLAGS_WIN = -std=c++17 -Wall -D_WIN32 -I$(INCLUDE_DIR)
LDFLAGS_WIN =
SRC_WIN = $(filter-out utils.cpp,$(SRC))
OBJ_WIN = $(SRC_WIN:%.cpp=$(OBJ_DIR)/%_win.o)
OUT_WIN = Tmanager.exe

.PHONY: all unix windows clean clean_unix clean_windows

# Default Rule - compile for Windows
all: windows

# Rule to compile and link for Unix
unix: $(OBJ_UNIX)
	$(CXX_UNIX) $(OBJ_UNIX) -o $(OUT_UNIX) $(LDFLAGS_UNIX)

# Rule to compile and link for Windows
windows: $(OBJ_WIN)
	$(CXX_WIN) $(CXXFLAGS_WIN) $(OBJ_WIN) -o $(OUT_WIN) $(LDFLAGS_WIN)

# Rule to compile .cpp to .o for Unix
$(OBJ_DIR)/%_unix.o: source/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX_UNIX) $(CXXFLAGS_UNIX) -c $< -o $@

# Rule to compile .cpp to .o for Windows
$(OBJ_DIR)/%_win.o: source/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX_WIN) $(CXXFLAGS_WIN) -c $< -o $@

# Clean-up rules
clean_windows:
	rm -f $(OBJ_DIR)/*_win.o $(OUT_WIN)

clean_unix:
	rm -f $(OBJ_DIR)/*_unix.o $(OUT_UNIX)

clean: clean_unix clean_windows

# Querido MinGW, ojala te caiga un camion encima
