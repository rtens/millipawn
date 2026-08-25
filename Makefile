CXX = g++ -g

SOURCES = $(shell find lib/src -type f -name *.cpp)
OBJECTS = $(patsubst %.cpp,obj/%.o,$(SOURCES))

INCLUDES = $(shell find lib/include -type f -name *.h)

TESTS = $(shell find test -type f -name *.cpp)
TEST_OBJECTS = $(patsubst %.cpp,obj/%.o,$(TESTS))

ifeq ($(OS),Windows_NT)
    BIN_EXT = .exe
else
    BIN_EXT = 
endif

default: test

%: bin/%$(BIN_EXT)
	$<

bin/test$(BIN_EXT): obj/main/test.o $(OBJECTS) $(TEST_OBJECTS)
	@mkdir -p $(dir $@)
	$(CXX) $< $(OBJECTS) $(TEST_OBJECTS) -o $@

bin/perft$(BIN_EXT): obj/main/perft.o $(OBJECTS)
	@mkdir -p $(dir $@)
	$(CXX) $< $(OBJECTS) -o $@

obj/%.o: %.cpp $(INCLUDES)
	@mkdir -p $(dir $@)
	$(CXX) -c $< -o $@

clean:
	rm -rf obj bin
