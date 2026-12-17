CMAKE ?= $$(which cmake)
OUTPUT_WINDOWS = dist-windows
OUTPUT_LINUX = dist-linux
BUILD_TYPE = Release

.PHONY: all clean windows linux

all: windows linux

windows:
	$(CMAKE) -B $(OUTPUT_WINDOWS) -DCMAKE_TOOLCHAIN_FILE=mingw_w64.cmake -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	$(CMAKE) --build $(OUTPUT_WINDOWS) -j$$(nproc)

linux:
	$(CMAKE) -B $(OUTPUT_LINUX) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	$(CMAKE) --build $(OUTPUT_LINUX) -j$$(nproc)
	ln -sf $(OUTPUT_LINUX)/compile_commands.json compile_commands.json

clean:
	rm -rf $(OUTPUT_WINDOWS) $(OUTPUT_LINUX)
