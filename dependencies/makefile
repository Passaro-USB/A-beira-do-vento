.PHONY: all
all: glfw-install glew-install 

.PHONY: clean
clean: clean-glew clean-glfw

.PHONY: clean-glew
clean-glew:
	rm -rf glew-install
	rm -rf glew-build
.PHONY: clean-glfw
clean-glfw:
	rm -rf glfw-install
	rm -rf glfw-build

glew-install: glew-build
	cmake --build glew-build --target install

glew-build:
	cmake -Bglew-build -Sglew/build/cmake -G"MinGW Makefiles" \
		-DCMAKE_INSTALL_PREFIX=glew-install \
		-DGLEW_BUILD_SHARED=ON \
		-DGLEW_BUILD_STATIC=ON \
		-DCMAKE_C_COMPILER=gcc \
		-DCMAKE_CXX_COMPILER=g++
	cmake --build glew-build

glfw-install: glfw-build
	cmake --build glfw-build --target install

glfw-build:
	cmake -Bglfw-build -Sglfw -G"MinGW Makefiles" \
		-DCMAKE_INSTALL_PREFIX=glfw-install \
		-DCMAKE_C_COMPILER=gcc \
		-DCMAKE_CXX_COMPILER=g++
	cmake --build glfw-build

