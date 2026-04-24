FLAGS= -g

SOURCES = $(wildcard *.c)
TARGETS = $(SOURCES:.c=)

all: $(TARGETS)

%: %.c
	mkdir -p bin
	gcc $< -o ./bin/$@ $(FLAGS)

clean:
	rm -rf ./bin
