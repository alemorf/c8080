CPP_FILES=$(shell find . -name "*.cpp" -not \( -path "./test*" -or -path "./build*" \))
H_FILES=  $(shell find . -name "*.h"   -not \( -path "./test*" -or -path "./build*" \))
DBG_FILES=$(addprefix build.debug/,$(CPP_FILES:%.cpp=%.o))
OBJ_FILES=$(addprefix build/,$(CPP_FILES:%.cpp=%.o))
W64_FILES=$(addprefix build.w64/,$(CPP_FILES:%.cpp=%.o))
W32_FILES=$(addprefix build.w32/,$(CPP_FILES:%.cpp=%.o))

STATIC=-static
ifeq ($(shell uname -o),Darwin)
       STATIC=
endif

all: ../c8080.debug files

.PHONY: clean
clean:
	rm -r -f build.debug build build.w64 build.w32 c8080.creator.user

.PHONY: release
release: ../c8080 ../c8080.exe ../c8080.win32.exe

.PHONY: files
files:
	find . -type f >c8080.files

../c8080.debug: ${DBG_FILES}
	g++ -g -O0 -Wall -Wno-switch $(STATIC) --std=c++17 -o $@ $^

build.debug/%.o: %.cpp
	mkdir -p $(dir $@)
	g++ -g -O0 -MD -Wall -Wno-switch --std=c++17 -c -o $@ $<

-include $(OBJ_FILES:.o=.d)

../c8080: ${OBJ_FILES}
	g++ -s -O2 -Wall -Wno-switch $(STATIC) --std=c++17 -o $@ $^

build/%.o: %.cpp
	mkdir -p $(dir $@)
	g++ -s -O2 -MD -Wall -Wno-switch --std=c++17 -c -o $@ $<

-include $(OBJ_FILES:.o=.d)

../c8080.exe: ${W64_FILES}
	x86_64-w64-mingw32-g++ -s -O2 -static --std=c++17 -o $@ $^

build.w64/%.o: %.cpp
	mkdir -p $(dir $@)
	x86_64-w64-mingw32-g++ -MD -O2 -static --std=c++17 -c -o $@ $<

-include $(W64_FILES:.o=.d)

../c8080.win32.exe: ${W32_FILES}
	i686-w64-mingw32-g++ -s -O2 -static --std=c++17 -o $@ $^

build.w32/%.o: %.cpp
	mkdir -p $(dir $@)
	i686-w64-mingw32-g++ -MD -O2 -static --std=c++17 -c -o $@ $<

-include $(W32_FILES:.o=.d)

.PHONY: check
check: 
	cppcheck --language=c++ --enable=all ${CPP_FILES} ${H_FILES}

.PHONY: format
format:
	clang-format -i ${CPP_FILES} ${H_FILES} $(shell find ../tests -name "*.c" -or -name "*.h") $(shell find ../include -name "*.c" -or -name "*.h")


