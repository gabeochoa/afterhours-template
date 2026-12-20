RAYLIB_PREFIX ?= $(shell brew --prefix raylib 2>/dev/null)
BREW_PREFIX ?= $(shell brew --prefix 2>/dev/null)
ifeq ($(strip $(RAYLIB_PREFIX)),)
RAYLIB_PREFIX := /opt/homebrew
endif
ifeq ($(strip $(BREW_PREFIX)),)
BREW_PREFIX := /opt/homebrew
endif

CXX ?= clang++
CC ?= clang
ENABLE_PROFILING ?= 1
OUTPUT := output
EXE := $(OUTPUT)/template.exe
TEST_EXE := $(OUTPUT)/settings_test.exe

FLAGS := -std=c++23 -g -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
	-Wno-missing-field-initializers -Wno-sign-conversion \
	-Wno-implicit-float-conversion -Wno-deprecated-volatile \
	-DAFTER_HOURS_USE_RAYLIB -DAFTER_HOURS_IMM_UI \
	-DAFTER_HOURS_ENABLE_E2E_TESTING -DAFTERHOURS_SETTINGS_OUTPUT_JSON \
	-DFMT_HEADER_ONLY -DAFTERHOURS_ENABLE_PROFILING=$(ENABLE_PROFILING) \
	-Ivendor -isystem vendor/afterhours/vendor -isystem $(RAYLIB_PREFIX)/include -isystem $(BREW_PREFIX)/include
LDFLAGS := $(RAYLIB_PREFIX)/lib/libraylib.a -framework OpenGL \
	-framework CoreFoundation -framework Cocoa -framework IOKit \
	-framework CoreGraphics -framework CoreVideo -framework QuartzCore \
	-framework CoreAudio -lobjc

LIBRARY_OBJS := $(OUTPUT)/files.o $(OUTPUT)/settings.o $(OUTPUT)/yyjson.o
HEADERS := $(wildcard src/*.h src/**/*.h)

.PHONY: all run test e2e check clean
all: $(EXE)

$(OUTPUT):
	mkdir -p $@

$(OUTPUT)/files.o: vendor/afterhours/src/plugins/files.cpp | $(OUTPUT)
	$(CXX) $(FLAGS) -c $< -o $@
$(OUTPUT)/settings.o: vendor/afterhours/src/plugins/settings.cpp | $(OUTPUT)
	$(CXX) $(FLAGS) -c $< -o $@
$(OUTPUT)/yyjson.o: vendor/afterhours/vendor/yyjson/yyjson.c | $(OUTPUT)
	$(CC) -O2 -c $< -o $@

$(EXE): src/main.cpp $(HEADERS) $(LIBRARY_OBJS)
	$(CXX) $(FLAGS) src/main.cpp $(LIBRARY_OBJS) $(LDFLAGS) -o $@

$(TEST_EXE): tests/settings_test.cpp src/settings.h src/app.h $(LIBRARY_OBJS)
	$(CXX) $(FLAGS) tests/settings_test.cpp $(LIBRARY_OBJS) $(LDFLAGS) -o $@

run: $(EXE)
	./$(EXE)

e2e: $(EXE)
	./$(EXE) --headless --test-script-dir tests/e2e

test: $(TEST_EXE) e2e
	./$(TEST_EXE)

check:
	python3 scripts/check_correct.py src

clean:
	rm -rf $(OUTPUT)
