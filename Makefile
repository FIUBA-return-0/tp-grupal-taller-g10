.PHONY: all test clean editor client common server build compile-debug

QT_PREFIX ?= $(HOME)/Qt/6.12.0/macos

compile-debug:
	rm -rf -- build/parties
	mkdir -p build/
	cmake -S . -B ./build -DCMAKE_BUILD_TYPE=Debug $(EXTRA_GENERATE)
	cmake --build  build/ $(EXTRA_COMPILE)

run-tests: compile-debug
	./build/taller_tests

editor:
	cmake -S editor -B build/editor -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH="$(QT_PREFIX)"
	cmake --build build/editor --target taller_editor --parallel

all: clean run-tests

clean:
	rm -Rf build/
