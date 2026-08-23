CXX = g++ -g

SOURCES = $(shell find lib/src -type f -name '*.cpp')
OBJECTS = $(patsubst %.cpp,obj/%.o,$(SOURCES))

TESTS = $(shell find test -type f -name '*.cpp')
TEST_OBJECTS = $(patsubst %.cpp,obj/%.o,$(TESTS))

%: bin/%
	$<

bin/test: obj/main/test.o $(OBJECTS) $(TEST_OBJECTS)
	@mkdir -p $(dir $@)
	$(CXX) $< $(OBJECTS) $(TEST_OBJECTS) -o $@

bin/perft: obj/main/perft.o $(OBJECTS)
	@mkdir -p $(dir $@)
	$(CXX) $< $(OBJECTS) -o $@

obj/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) -c $< -o $@

clean:
	rm -rf obj bin
