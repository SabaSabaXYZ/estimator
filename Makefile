CMAKE ?= $$(which cmake)
OUTPUT_WINDOWS = dist-windows
OUTPUT_LINUX = dist-linux
OUTPUT_WINDOWS_TUI = dist-windows-tui
OUTPUT_LINUX_TUI = dist-linux-tui
BUILD_TYPE = Release

.PHONY: all clean tui gui wintui lintui windows linux

all: tui gui

tui: wintui lintui

gui: windows linux

wintui:
	$(CMAKE) -B $(OUTPUT_WINDOWS_TUI) -DCMAKE_TOOLCHAIN_FILE=mingw_w64.cmake -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) -DTUI=1
	$(CMAKE) --build $(OUTPUT_WINDOWS_TUI) -j$$(nproc)

lintui:
	$(CMAKE) -B $(OUTPUT_LINUX_TUI) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) -DTUI=1
	$(CMAKE) --build $(OUTPUT_LINUX_TUI) -j$$(nproc)
	ln -sf $(OUTPUT_LINUX_TUI)/compile_commands.json compile_commands.json

windows:
	$(CMAKE) -B $(OUTPUT_WINDOWS) -DCMAKE_TOOLCHAIN_FILE=mingw_w64.cmake -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	$(CMAKE) --build $(OUTPUT_WINDOWS) -j$$(nproc)

linux:
	$(CMAKE) -B $(OUTPUT_LINUX) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	$(CMAKE) --build $(OUTPUT_LINUX) -j$$(nproc)

clean:
	rm -rf $(OUTPUT_WINDOWS) $(OUTPUT_LINUX) $(OUTPUT_WINDOWS_TUI) $(OUTPUT_LINUX_TUI)
