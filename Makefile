REPO_ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
CXX      := g++
CXXFLAGS := -std=gnu++17 -g -O2 -pipe -Wall -Wextra
CPPFLAGS := -I$(REPO_ROOT)/algo -MMD -MP
LDFLAGS  :=
DEBUG_FLAGS := -DLOCAL

WD         := $(CURDIR)
SRC        := $(abspath $(WD)/a.cpp)

REL_DIR := $(patsubst $(REPO_ROOT)/%,%,$(WD))
ifeq ($(WD),$(REPO_ROOT))
REL_DIR :=
endif

BUILD_DIR := $(REPO_ROOT)/build/$(REL_DIR)
BIN       := $(BUILD_DIR)/a
OBJ       := $(BUILD_DIR)/a.o
DEP       := $(OBJ:.o=.d)

.PHONY: all run clean help

all: $(BIN)
	@ln -sf $(BIN) $(WD)/a.link

$(BIN): $(OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(OBJ): $(SRC)
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEBUG_FLAGS) -c $< -o $@

-include $(DEP)

run: all
	@if ls $(WD)/in* >/dev/null 2>&1; then \
		for f in $(WD)/in*; do \
			name=$$(basename "$$f"); \
			echo "==> $$name"; \
			/usr/bin/time -f ' %es | %M KB' ./a.link < "$$f" || exit 1; \
			echo ""; \
		done; \
	else \
		echo "No input files found."; \
	fi

clean:
	@echo "Cleaning links..."
	@find $(REPO_ROOT) -type l -delete
	@echo "Cleaning build directory..."
	@rm -rf "$(REPO_ROOT)/build" 2>/dev/null || true

help:
	@echo "Usage:"
	@echo "  make            # builds ./a.cpp in current dir"
	@echo "  make run        # runs ./a with every in* file in this dir"
	@echo "  make clean      # removes build files"
