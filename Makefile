CXXFLAGS := -g -O3 -std=c++20 -fvisibility=hidden -rdynamic -Wall -Wpedantic $(shell pkg-config --cflags --libs readline dbus-1 libcurl)

srcs := $(shell fd "\.cpp" -t f src/)
objs := $(srcs:src/%.cpp=obj/%.o)
deps := $(objs:%.o=%.d)

binary := SLSsteamclient

build:
	make -j $(nproc) $(binary)

$(binary): $(objs)
	ccache $(CXX) $(CXXFLAGS) $^ -o $@

-include $(deps)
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
