CXXFLAGS := -std=c++17 -pthread -Wall -Wextra -Werror -pedantic
.PHONY: check demo clean
check: build/tests
	./build/tests
demo: build/demo
	./build/demo
build/%: %.cpp parking.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@
clean:
	rm -f build/tests build/demo
