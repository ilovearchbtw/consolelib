CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra \
	-Os -static -ffunction-sections \
 	-fdata-sections -Wl,--gc-sections
#    -s
#For configuration file:
#CXXFLAGS += $(strip $(file < config))
LDFLAGS =
#LIBS = -lcrypto -lpthread

TARGET = example

#SRC = $(wildcard src/*.cpp lib/*.cpp)
#OBJ = $(SRC:src/%.cpp=build/%.o)

SRC := $(wildcard src/*.cpp lib/*.cpp)
OBJ := $(patsubst %.cpp,build/%.o,$(SRC))

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS) $(LIBS)
	strip --strip-all $(TARGET)

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

cleanbin:
	rm -f $(TARGET)

mrproper: clean

distclean: mrproper
