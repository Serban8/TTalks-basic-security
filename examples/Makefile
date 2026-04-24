# filter out hidden directories using 'find'
SUBDIRS := $(shell find . -maxdepth 1 -type d -not -path '*/.*' -not -path '.')

TARGETS := all clean

.PHONY: $(TARGETS) $(SUBDIRS)

all: $(SUBDIRS)

$(TARGETS): $(SUBDIRS)

$(SUBDIRS):
	@echo "------------------------------------------------"
	@echo "Building target '$(MAKECMDGOALS)' in directory: $@"
	@echo "------------------------------------------------"
	$(MAKE) -C $@ $(MAKECMDGOALS)
