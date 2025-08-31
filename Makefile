BUILD_DIR = ./build

.PHONY: cmake build run clean-build clean

cmake-build:
	@mkdir -p $(BUILD_DIR)
	(pushd $(BUILD_DIR) && cmake .. -DTESTING=OFF && popd)

build: cmake-build
	$(MAKE) -C $(BUILD_DIR) -j${shell $(($(nproc) - 1))}

clean-build:
	$(MAKE) -C $(BUILD_DIR) clean

clean:
	rm -rf $(BUILD_DIR)/*
