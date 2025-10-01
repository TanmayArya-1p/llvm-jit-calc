test: build
	@echo "\nRunning Test Code:"
	cd build && ./jit-calc ../code.txt

build:
	mkdir -p build
	cd build && cmake ..
	cd build && make

clean:
	rm -rf build/*

.PHONY: test build clean
