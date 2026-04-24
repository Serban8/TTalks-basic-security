FLAGS= -g -lsqlite3

SOURCES = $(wildcard *.c)
TARGETS = $(SOURCES:.c=)

BIN_TARGETS = $(addprefix bin/, $(TARGETS))

all: $(BIN_TARGETS)

bin/%: %.c
	@mkdir -p bin
	gcc $< -o $@ $(FLAGS)

clean:
	rm -rf ./bin
