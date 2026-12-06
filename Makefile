.PHONY: all clean build debug

all: clean build 

build:
	mkdir -p build
	cd build && cmake ../ && $(MAKE) -j$$(nproc)

debug: clean
	mkdir -p build
	cd build && cmake -DCMAKE_BUILD_TYPE=Debug ../ && $(MAKE) -j$$(nproc)

clean: 
	rm -rf build


