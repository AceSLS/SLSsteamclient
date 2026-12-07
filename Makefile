CXXFLAGS := -g -O3 -std=c++20 $(shell pkg-config --cflags --libs readline)

srcs := $(shell fd "\.(c|h)pp" -t f src/)

binary := SLSsteamclient

$(binary): $(srcs)
	ccache $(CXX) $(CXXFLAGS) $^ -o $(binary)

run-client: $(binary)
	./run.sh -client

run-server: $(binary)
	./wrap.sh

clean:
	-rm $(binary)

.PHONY: build run
