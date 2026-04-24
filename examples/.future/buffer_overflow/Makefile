FLAGS=-fno-stack-protector -no-pie -g --std=c11

SOURCES = $(wildcard *.c)
TARGETS = $(SOURCES:.c=)

all: $(TARGETS)

%: %.c
	mkdir -p bin
	gcc $< -o ./bin/$@ $(FLAGS)

overflow_3: overflow_3.c
	mkdir -p bin
	gcc $< -o ./bin/$@ $(FLAGS) -zexecstack

clean:
	rm -rf ./bin
