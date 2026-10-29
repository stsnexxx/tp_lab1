CXX      = c++
# C++17 есть в любом компиляторе последних лет, в том числе в MinGW и Visual Studio
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
SRC     := $(wildcard src/*.cpp)
BIN     := build/publication

.PHONY: setup run clean

setup:
	@if command -v $(CXX) >/dev/null 2>&1; then \
		echo "Компилятор уже установлен: $$($(CXX) --version | head -1)"; \
	elif [ "$$(uname)" = Darwin ]; then xcode-select --install; \
	elif command -v apt-get >/dev/null; then sudo apt-get update && sudo apt-get install -y g++; \
	elif command -v dnf >/dev/null; then sudo dnf install -y gcc-c++; \
	elif command -v pacman >/dev/null; then sudo pacman -S --needed --noconfirm gcc; \
	else echo "Не удалось определить пакетный менеджер, установите компилятор C++ вручную"; exit 1; fi

run: $(BIN)
	@./$(BIN)

$(BIN): $(SRC) $(wildcard src/*.h)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

clean:
	rm -rf build
