CXXFLAGS := -g -O3 -std=c++20 -fvisibility=hidden -rdynamic -Wall -Wpedantic $(shell pkg-config --cflags --libs dbus-1 libcurl ncursesw)
CXXFLAGS += -I"libs/tree-sitter-slssteamclient/bindings/c/tree_sitter/"
LDFLAGS := -Wl,--no-undefined -Wl,--as-needed

srcs := $(shell find src/ -type f -iname "*\.cpp")
objs := $(srcs:src/%.cpp=obj/%.o)
deps := $(objs:%.o=%.d)

binary := SLSsteamclient

ifneq (,$(shell command -v ccache))
	#CXX := ccache $(CXX)
endif

build:
	make -j $(nproc) $(binary)

$(binary): $(objs) libs/readline/libreadline.a libs/tree-sitter/libtree-sitter.a libs/tree-sitter-slssteamclient/libtree-sitter-slssteamclient.a
	$(CXX) $(CXXFLAGS) $^ -o $@

-include $(deps)
obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

libs/readline/libreadline.a:
	cd libs/readline && ./configure && make -j $(nproc)

libs/tree-sitter/libtree-sitter.a:
	cd libs/tree-sitter && make -j $(nproc)

libs/tree-sitter-slssteamclient/libtree-sitter-slssteamclient.a:
	cd libs/tree-sitter-slssteamclient && tree-sitter generate && make -j $(nproc)

run-client: $(binary)
	./run.sh -client

run-server: $(binary)
	./wrap.sh

clean:
	-rm $(binary)
	-rm -rfv "obj/"

.PHONY: build run
