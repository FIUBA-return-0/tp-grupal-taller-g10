.PHONY: all test clean editor client common server build compile-debug

QT_PREFIX ?= $(HOME)/Qt/6.12.0/macos
TEST_BUILD_DIR ?= build/protocol-tests

compile-debug:
	rm -rf -- build/parties
	mkdir -p build/
	cmake -S . -B ./build -DCMAKE_BUILD_TYPE=Debug $(EXTRA_GENERATE)
	cmake --build  build/ $(EXTRA_COMPILE)

run-tests: compile-debug
	./build/taller_tests

test:
	cmake -S . -B "$(TEST_BUILD_DIR)" $(EXTRA_GENERATE) -DWITH_SDL=OFF -DBUILD_TESTING=ON
	cmake --build "$(TEST_BUILD_DIR)" --target taller_tests $(EXTRA_COMPILE)
	GTEST_COLOR=yes ctest --test-dir "$(TEST_BUILD_DIR)" --output-on-failure -V

editor:
	cmake -S editor -B build/editor -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH="$(QT_PREFIX)"
	cmake --build build/editor --target taller_editor --parallel

all: clean run-tests

clean:
	rm -Rf build/
