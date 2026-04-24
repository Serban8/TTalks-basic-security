FLAGS = -g

CPP_SOURCES = $(wildcard *.cpp)
CPP_TARGETS = $(CPP_SOURCES:.cpp=)

BIN_TARGETS = $(addprefix bin/, $(CPP_TARGETS))

all: $(BIN_TARGETS)

bin/%: %.cpp
	@mkdir -p bin
	g++ $< -o $@ $(FLAGS)

clean:
	rm -rf ./bin