FLAGS=-fno-stack-protector -no-pie -g

SOURCES = $(wildcard *.c)
TARGETS = $(SOURCES:.c=)

BIN_TARGETS = $(addprefix bin/, $(TARGETS))

all: $(BIN_TARGETS)

noflags: bin/overflow_1_noflags bin/overflow_2_noflags

bin/overflow_1_noflags: overflow_1.c
	@mkdir -p bin
	gcc $< -o $@ -g

bin/overflow_2_noflags: overflow_2.c
	@mkdir -p bin
	gcc $< -o $@ -g

bin/%: %.c
	@mkdir -p bin
	gcc $< -o $@ $(FLAGS)

clean:
	rm -rf ./bin
