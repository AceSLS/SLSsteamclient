CXXFLAGS := -g -O3 -std=c++20 -fvisibility=hidden -rdynamic -Wall -Wpedantic $(shell pkg-config --cflags --libs dbus-1 libcurl ncursesw)
CXXFLAGS += -I"libs/tree-sitter-slssteamclient/bindings/c/tree_sitter/"
#CXXFLAGS += -fsanitize=address,undefined
LDFLAGS := -Wl,--no-undefined -Wl,--as-needed

srcs := $(shell find src/ -type f -iname "*\.cpp")
objs := $(srcs:src/%.cpp=obj/%.o)
deps := $(objs:%.o=%.d)
libs := libs/readline/libreadline.a libs/tree-sitter/libtree-sitter.a libs/tree-sitter-slssteamclient/libtree-sitter-slssteamclient.a

binary := SLSsteamclient

ifneq (,$(shell command -v ccache))
	#CXX := ccache $(CXX)
endif

build: sub-makes
	make -j $(nproc) $(binary)

$(binary): $(objs) $(libs)
	$(CXX) $(CXXFLAGS) $^ -o $@

-include $(deps)
obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

libs/readline/Makefile:
	cd libs/readline && ./configure

# Make extra target, since it's own makefile does not check stuff
libs/tree-sitter-slssteamclient/libtree-sitter-slssteamclient.a: libs/tree-sitter-slssteamclient/grammar.js
	cd libs/tree-sitter-slssteamclient && tree-sitter generate && make -j $(nproc)

sub-makes: libs/readline/Makefile libs/tree-sitter-slssteamclient/libtree-sitter-slssteamclient.a
	cd libs/readline && make -j $(nproc)
	cd libs/tree-sitter && make -j $(nproc)

run-client: build
	./run.sh -client

run-server: build
	./wrap.sh

clean:
	-rm $(binary)
	-rm -rfv "obj/"

.PHONY: build run sub-makes configure
