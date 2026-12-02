# CIT211 App Store - Build System
CC := gcc
CFLAGS := -std=c99 -O2

APPS := calculator textedit fileman clock notepad make var
BUILD := build

.PHONY: all clean

all: $(BUILD) $(addprefix $(BUILD)/,$(APPS))

$(BUILD):
	mkdir -p $@

$(BUILD)/%: %.c | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf $(BUILD)
