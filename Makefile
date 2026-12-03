FORMAT_FILES := $(shell find include src tests -name '*.hpp' -o -name '*.cpp')

.PHONY: check configure build test lint format clean
check: build test lint

configure:
	cmake --preset dev

build: configure
	cmake --build --preset dev

test: build
	ctest --preset dev

lint:
	clang-format --dry-run --Werror $(FORMAT_FILES)

format:
	clang-format -i $(FORMAT_FILES)

clean:
	rm -rf build
