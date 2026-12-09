CXXFLAGS := -g -O3 -std=c++20 -fvisibility=hidden -rdynamic -Wall -Wpedantic $(shell pkg-config --cflags --libs readline)

srcs := $(shell fd "\.cpp" -t f src/)
objs := $(srcs:src/%.cpp=obj/%.o)

binary := SLSsteamclient

build:
	make -j $(nproc) $(binary)

$(binary): $(objs)
	ccache $(CXX) $(CXXFLAGS) $^ -o $@

obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	ccache $(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run-client: $(binary)
	./run.sh -client

run-server: $(binary)
	./wrap.sh

clean:
	-rm $(binary)
	-rm -rfv "obj/"

.PHONY: build run
