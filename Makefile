BUILD_DIR := build

.PHONY: all test bench coverage clean

all:
	cmake -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD_DIR)

test:
	cmake -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DTIGZ_SANITIZE=ON
	cmake --build $(BUILD_DIR)
	ctest --test-dir $(BUILD_DIR) --output-on-failure

bench:
	cmake -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD_DIR)
	ctest --test-dir $(BUILD_DIR) -L bench --output-on-failure

coverage:
	cmake -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DTIGZ_COVERAGE=ON
	cmake --build $(BUILD_DIR)
	ctest --test-dir $(BUILD_DIR) --output-on-failure
	gcov -b $(BUILD_DIR)/CMakeFiles/tigz.dir/src/*.c.o

clean:
	rm -rf $(BUILD_DIR)
